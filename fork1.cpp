#include <unistd.h>
#include <iostream>
using namespace std;
int a = 10;  // 数据段

int main() {

    cout << "Before Forking Process!";
    fflush(stdout);
    int b = 20; // 栈
    int* c = new int(30); // 堆
    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Fork failed!" << endl;
        return 1;
    } else if (pid == 0) {
        // Child process
        a += 100, b += 100, *c += 100;
        printf("a: %d, b: %d, c: %d\n", a, b, *c);
        cout << "Hello from Child Process! PID: " << getpid()  << ", ParentPID: " << getppid() << endl;
    } else {
        // Parent process
        sleep(3);
        printf("a: %d, b: %d, c: %d\n", a, b, *c);
        cout << "Hello from Parent Process! PID: " << getpid() << ", Child PID: " << pid << endl;
    }
    return 0;
}