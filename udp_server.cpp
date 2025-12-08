#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <unistd.h>
using namespace std;

int main() {
    int socketFd = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);
    int ret = bind(socketFd, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // 实现一对多，一个fd接收多个客户端的数据
    while (1) {
        // 必须recvfrom后才能获取客户端地址信息
        char buf[1024] = {0};
        sockaddr_in clientAddr;
        socklen_t addrLen = sizeof(clientAddr);
        recvfrom(socketFd, buf, sizeof(buf), 0, (sockaddr*)&clientAddr, &addrLen);
        printf("Client IP: %s, Port: %d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));
        printf("Received data : %s\n", buf);

        printf("Echoing back to client first time\n");
        sendto(socketFd, buf, sizeof(buf), 0, (sockaddr*)&clientAddr, addrLen);
        printf("Echoing back to client second time\n");
        sendto(socketFd, buf, sizeof(buf), 0, (sockaddr*)&clientAddr, addrLen);
    }
    close(socketFd);
    return 0;
}