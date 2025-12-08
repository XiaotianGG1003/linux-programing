#include <sys/socket.h>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
using namespace std;

int main()
{
    // 创建TCP socket
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        cerr << "创建socket失败" << endl;
        return 1;
    }

    // 设置服务器地址
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);  // 服务器端口
    // 方式一 inet_pton/inet_addr赋值结果已是网络字节序
    // server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");  // 服务器IP地址
    // inet_pton(AF_INET, "192.168.1.1", &server_addr.sin_addr); // 服务器IP地址
    // 方式二 直接赋值主机字节序后转换为网络字节序
    // server_addr.sin_addr.s_addr = htonl(0xc0a80101); // 服务器IP地址
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 验证地址和端口
    char ip_buf[INET_ADDRSTRLEN];
    printf("服务器地址：%s:%d\n", 
           inet_ntop(AF_INET, &server_addr.sin_addr, ip_buf, sizeof(ip_buf)),
           ntohs(server_addr.sin_port)); // 网络字节序→主机字节序，方便阅读
    // 连接到服务器
    int ret = connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (ret != 0) {
        cerr << "连接服务器失败" << endl;
        close(client_fd);
        return 1;
    }
    cout << "成功连接到服务器" << endl;

    fd_set readfds;
    char buf[1024] = {0};    
    while (1) {
        FD_ZERO(&readfds);
        FD_SET(client_fd, &readfds);
        FD_SET(STDIN_FILENO, &readfds);

        select(client_fd + 1, &readfds, nullptr, nullptr, nullptr);
        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            memset(buf, 0, sizeof(buf));
            int ret = read(STDIN_FILENO, buf, sizeof(buf));
            if (ret == 0) {
                cout << "客户都端输入结束，关闭连接" << endl;
                break;
            }
            send(client_fd, buf, strlen(buf), 0);
            cout << "发送消息: " << buf;
        } else if (FD_ISSET(client_fd, &readfds)) {
            memset(buf, 0, sizeof(buf));
            int ret = recv(client_fd, buf, sizeof(buf), 0);
            if (ret == 0) {
                cout << "服务器关闭连接" << endl;
                break;
            }
            cout << "从服务器收到消息: " << buf;
        }
    }

    // 关闭socket
    close(client_fd);
    cout << "连接已关闭" << endl;

    return 0;
}