#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
using namespace std;

int main()
{
    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Fork failed" << endl;
        return 1;
    } else if (pid == 0) {
        int fd = open("named_pipe", O_WRONLY);

        sleep(5);
        cout << "Child process writing to pipe..." << endl;
        write(fd, "Hello from child process", 24);
        close(fd);
    } else {
        int fd = open("named_pipe", O_RDONLY);
        char buffer[100];
        ssize_t n = read(fd, buffer, sizeof(buffer));
        cout << "Parent received: " << string(buffer, n) << endl;
        close(fd);
    }
    // 删除管道文件
    unlink("named_pipe");
    return 0;
}