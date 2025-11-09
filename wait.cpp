#include <sys/wait.h>
#include <iostream>
using namespace std;

void print_status(int status) {
    if (WIFEXITED(status)) { // 子进程是否正常终止
        cout << "Child exited with code: " << WEXITSTATUS(status) << endl;
    } else if (WIFSIGNALED(status)) { // 子进程是否异常终止
        cout << "Child terminated by signal: " << WTERMSIG(status) << endl;
    } else {
        cout << "Child stopped or continued" << endl;
    }
}

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Fork failed!" << endl;
        return 1;
    } else if (pid == 0) {
        // Child process
        cout << "Hello from Child Process! PID: " << getpid() << endl;
        exit(122);
        // sleep(5);
    } else {
        // Parent process
        sleep(10);
        int status;
        pid_t waitedPid = wait(&status);
        cout << "Hello from Parent Process! " << waitedPid << " terminated" << endl;
        print_status(status);
    }
    return 0;
}