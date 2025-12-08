#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#define MAX_EVENTS 10
#define PORT 9000
#define BUF_SIZE 10  // 每次只读10字节，模拟未读完数据的场景

int set_nonblock(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl F_GETFL failed");
        return -1;
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL O_NONBLOCK failed");
        return -1;
    }
    return 0;
}

// 创建监听socket
int create_listen_fd() {
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // 设置端口复用，避免重启程序端口占用
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) == -1) {
        perror("listen failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    return listen_fd;
}

int main() {
    int listen_fd = create_listen_fd();
    int epoll_fd = epoll_create1(0);  // 创建epoll实例
    if (epoll_fd == -1) {
        perror("epoll_create1 failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    // 将监听fd加入epoll（默认LT模式，不设置EPOLLET）
    struct epoll_event ev;
    ev.events = EPOLLIN;  // 监听读事件
    ev.data.fd = listen_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev) == -1) {
        perror("epoll_ctl add listen_fd failed");
        close(listen_fd);
        close(epoll_fd);
        exit(EXIT_FAILURE);
    }

    struct epoll_event events[MAX_EVENTS];
    printf("epoll LT + 阻塞IO 服务端启动，端口：%d\n", PORT);

    while (1) {
        // epoll_wait：唯一“合法”的阻塞点
        int n = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (n == -1) {
            perror("epoll_wait failed");
            break;
        }

        // 遍历触发的事件
        for (int i = 0; i < n; i++) {
            int fd = events[i].data.fd;

            // 处理新连接
            if (fd == listen_fd) {
                struct sockaddr_in client_addr;
                socklen_t client_len = sizeof(client_addr);
                int conn_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &client_len);
                if (conn_fd == -1) {
                    perror("accept failed");
                    continue;
                }
                printf("新客户端连接：%s:%d (fd=%d)\n", 
                       inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), conn_fd);
                
                // set_nonblock(conn_fd);
                // 将客户端fd加入epoll（LT模式，阻塞IO）
                ev.events = EPOLLIN | EPOLLET;  // 不设置EPOLLET，默认LT
                ev.data.fd = conn_fd;
                if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, conn_fd, &ev) == -1) {
                    perror("epoll_ctl add conn_fd failed");
                    close(conn_fd);
                }

            }
            // 处理客户端读事件
            else if (events[i].events & EPOLLIN) {
                char buf[BUF_SIZE];
                printf("开始循环读取 fd=%d 数据\n", fd);
                // 循环read：直到缓冲区空（阻塞）
                while (1) {
                    ssize_t len = read(fd, buf, BUF_SIZE-1);
                    if (len > 0) {  // 读到数据
                        buf[len] = '\0';
                        printf("fd=%d 读%d字节：%s\n", fd, len, buf);
                    } else if (len == 0) {  // 客户端关闭
                        printf("fd=%d 客户端关闭\n", fd);
                        close(fd);
                        break;
                    } else {  // read错误
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                            // 缓冲区数据已读完，退出循环
                            break;
                        } else {
                            perror("read error");
                            close(fd);
                            break;
                        }
                        
                    }
                }
                printf("循环read结束（如果卡住，说明阻塞了）\n"); // 这句话永远打不出来
            }
        }
    }

    close(listen_fd);
    close(epoll_fd);
    return 0;
}