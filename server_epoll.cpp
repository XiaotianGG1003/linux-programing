#include <iostream>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <signal.h>
#include <set>
#include <vector>
#include <fcntl.h>
#include <unordered_map>
using namespace std;
#define MAX_EVENTS 1024

int main()
{
    signal(SIGPIPE, SIG_IGN); // Ignore SIGPIPE signals
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    int on = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    int ret = bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    if (ret != 0) {
        cerr << "Bind failed." << endl; 
        return 1;
    }   

    listen(sockfd, 10);
    cout << "Server listening on port 8080..." << endl;

    int epollfd = epoll_create1(EPOLL_CLOEXEC);
    if (epollfd == -1) {
        cerr << "epoll_create1 failed." << endl;
        close(sockfd);
        return 1;
    }

    epoll_event ev;
    ev.events = EPOLLIN | EPOLLET; // 边沿触发
    ev.data.fd = sockfd;
    epoll_ctl(epollfd, EPOLL_CTL_ADD, sockfd, &ev);
    ev.data.fd = STDIN_FILENO;
    epoll_ctl(epollfd, EPOLL_CTL_ADD, STDIN_FILENO, &ev);

    epoll_event events[MAX_EVENTS];
    char buf[1024] = {0};
    unordered_map<int, time_t> connLastActive; // 所有连接的客户端FD集合
    while (1) {
        
        int readyFds = epoll_wait(epollfd, events, MAX_EVENTS, 3000);

        if (readyFds == -1) {
            cerr << "epoll_wait failed." << endl;
            break;
        } else if (readyFds == 0) {
            // Timeout, no events
            vector<int> toClose;
            for (const auto& [clientFd, lastActive] : connLastActive) {
                if (time(nullptr) - lastActive >= 10) { // 10秒无活动则关闭连接
                    toClose.push_back(clientFd);
                }
            }
            for (int fd : toClose) {
                cout << "Closing inactive connection, FD: " << fd << endl;
                ev.data.fd = fd;
                epoll_ctl(epollfd, EPOLL_CTL_DEL, fd, &ev);
                connLastActive.erase(fd);
                close(fd);
            }
            cout << "epoll_wait timeout, no events." << endl;
            continue;
        }
        for (int i = 0; i < readyFds; ++i) {
            int fd = events[i].data.fd;
            if (fd == sockfd) {
                struct sockaddr_in clientAddr;
                clientAddr.sin_family = AF_INET;
                socklen_t clientAddrLen = sizeof(clientAddr);
                int connfd = accept(sockfd, (struct sockaddr*)&clientAddr, &clientAddrLen);
                if (connfd < 0) {
                    cerr << "Accept failed." << endl;
                    continue;
                }
                printf("Accepted connection from %s:%d, connected FD: %d\n", 
                    inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port), connfd);

                ev.data.fd = connfd;
                epoll_ctl(epollfd, EPOLL_CTL_ADD, connfd, &ev);
                connLastActive[connfd] = time(nullptr);
                // int fstatus = fcntl(connfd, F_GETFL, 0);
                // fcntl(connfd, F_SETFL, fstatus | O_NONBLOCK); // 将文件描述符设置非阻塞

            } else if (fd == STDIN_FILENO) {
                memset(buf, 0, sizeof(buf));
                int ret = read(STDIN_FILENO, buf, sizeof(buf));
                if (ret == 0) {
                    cout << "Server input ended, shutting down." << endl;
                    for (const auto& [clientFd, lastActive] : connLastActive) {
                        close(clientFd);
                    }
                    close(sockfd);
                    close(epollfd);
                    return 0;
                }
                // Broadcast to all connected clients
                for (const auto& [clientFd, lastActive] : connLastActive) {
                    send(clientFd, buf, strlen(buf), 0);
                }
                cout << "Sent to clients: " << buf;
            } else if (events[i].events & EPOLLIN) {
                memset(buf, 0, sizeof(buf));
                int ret = recv(fd, buf, sizeof(buf), 0);
                if (ret == 0) {
                    cout << "Client disconnected, FD: " << fd << endl;
                    ev.data.fd = fd;
                    epoll_ctl(epollfd, EPOLL_CTL_DEL, fd, &ev);
                    connLastActive.erase(fd);
                    close(fd);
                    continue;
                }
                cout << "Received from client " << fd << ": " << buf << endl;
                
                // 模拟循环读取所有数据
                // memset(buf, 0, sizeof(buf));
                // ret = recv(fd, buf, sizeof(buf), 0);
                // ret = recv(fd, buf, sizeof(buf), MSG_DONTWAIT);
                // cout << "Received from client " << fd << ": " << buf << endl;

                connLastActive[fd] = time(nullptr); // 更新最后活跃时间
                // Echo back to all connected clients
                for (const auto& [clientFd, lastActive] : connLastActive) {
                    if (clientFd != fd) { // 不回显给发送者
                        send(clientFd, buf, ret, 0);
                    }
                }
            } 
        }
        
    }
    close(epollfd);
    close(sockfd);
    return 0;
}