#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
using namespace std;

int main() {
    int socketFd = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);
    sendto(socketFd, "Hello, server!", 14, 0, (sockaddr*)&serverAddr, sizeof(serverAddr));

    char buf[1024] = {0};
    recvfrom(socketFd, buf, sizeof(buf), 0, nullptr, nullptr);
    printf("Received from server: %s\n", buf);

    memset(buf, 0, sizeof(buf));
    recvfrom(socketFd, buf, sizeof(buf), 0, nullptr, nullptr);
    printf("Received from server: %s\n", buf);
    close(socketFd);
    return 0;
}