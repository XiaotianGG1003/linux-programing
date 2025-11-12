#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
using namespace std;

int main() {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        cerr << "Pipe creation failed" << endl;
        return 1;
    }
    pid_t cpid = fork();
    if (cpid == -1) {
        cerr << "Fork failed" << endl;
        return 1;
    }
    if (cpid == 0) {
        close(pipefd[0]);
        write(pipefd[1], "Hello from child", 16);
        cout << "Child sent message" << endl;
        return 0;
    } else if (cpid > 0) {
        close(pipefd[1]);
        wait(NULL); // Wait for child to finish
        char buffer[100];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer));
        cout << "Parent received: " << string(buffer, n) << endl;
        return 0;
    }
    return 0;
}