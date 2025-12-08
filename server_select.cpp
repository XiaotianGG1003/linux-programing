#include <iostream>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <signal.h>
using namespace std;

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
    // 需要监听的文件描述符集合
    fd_set readfds;
    int maxfd = sockfd;
    // 记录所有已连接的客户端
    int connectedClients[FD_SETSIZE] = {0};


    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        FD_SET(STDIN_FILENO, &readfds);
        for (int i = 0; i <= maxfd; ++i) {
            if (connectedClients[i]) {
                FD_SET(i, &readfds);
            }
        }

        select(maxfd + 1, &readfds, nullptr, nullptr, nullptr);
        char buf[1024] = {0};

        if (FD_ISSET(sockfd, &readfds)) {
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

            connectedClients[connfd] = 1;
            maxfd = max(maxfd, connfd);
        } else if (FD_ISSET(STDIN_FILENO, &readfds)) {
            int ret = read(STDIN_FILENO, buf, sizeof(buf));
            if (ret == 0) {
                cout << "Standard input closed, shutting down server." << endl;
                break;
            }
            // read 会读取换行符，buf中包含换行符
            cout << "Input from stdin: " << buf;
            // Broadcast to all connected clients
            for (int i = 0; i <= maxfd; ++i) {
                if (connectedClients[i]) {
                    cout << "Sending to client " << i << ": " << buf;
                    int ret = send(i, buf, strlen(buf), 0);
                    cout << "Sent " << ret << " bytes to client " << i << endl;
                }
            }
        } else {
            // receieve message from client
            for (int i = 0; i <= maxfd; ++i) {
                if (connectedClients[i] && FD_ISSET(i, &readfds)) {
                    memset(buf, 0, sizeof(buf));
                    int ret = recv(i, buf, sizeof(buf), 0);
                    if (ret == 0) {
                        cout << "Client " << i << " disconnected" << endl;
                        connectedClients[i] = 0;
                        close(i);
                        continue;
                    }
                    cout << "Received from client " << i << ": " << buf;
                    // Echo back to all clients
                    for (int j = 0; j <= maxfd; ++j) {
                        if (connectedClients[j] && i != j) {
                            send(j, buf, strlen(buf), 0);
                        }
                    }
                }
            }
        }
    }

    close(sockfd);
    return 0;
}