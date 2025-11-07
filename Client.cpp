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
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        cerr << "创建socket失败" << endl;
        return 1;
    }

    // 设置服务器地址
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);  // 服务器端口
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // 服务器IP地址

    // 连接到服务器
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        cerr << "连接服务器失败" << endl;
        close(sockfd);
        return 1;
    }

    cout << "成功连接到服务器" << endl;

    // 发送数据到服务器
    const char* message = "Hello, Server!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        cerr << "发送数据失败" << endl;
        close(sockfd);
        return 1;
    }

    cout << "发送消息: " << message << endl;

    // 接收服务器响应
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        cerr << "接收数据失败" << endl;
        close(sockfd);
        return 1;
    }

    cout << "收到服务器响应: " << buffer << endl;

    // 关闭socket
    close(sockfd);
    cout << "连接已关闭" << endl;

    return 0;
}