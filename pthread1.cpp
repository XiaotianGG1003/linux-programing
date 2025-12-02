#include <iostream>
#include <unistd.h>
#include <pthread.h>
using namespace std;

void* start_routine(void* args) {
    char* str = (char *)args;
    cout << "Argument: " << str << endl;
    printf("Thread: PID: %d, PPID: %d, TID: %lu\n", getpid(), getppid(), pthread_self());
    
    int ret = 100;
    // pthread_exit((void *)ret);
    return (void *)ret;
}

int main () {

    pthread_t tid;
    char* arg = "Hello, Thread!";
    if (pthread_create(&tid, nullptr, start_routine, arg) != 0) {
        cerr << "Failed to create thread" << endl;
        return -1;
    }
    printf("Main: Created thread with TID: %lu\n", tid);
    printf("Main: PID: %d, PPID: %d, TID: %lu\n", getpid(), getppid(), pthread_self());

    // pthread_detach(tid); // 分离线程, 主线程无法获取子线程的返回值
    int result;
    // 等待线程结束并获取返回值
    if (pthread_join(tid, (void**)&result) != 0) {
        cerr << "Failed to join thread" << endl;
        sleep(3);
        return -1;
    }
    printf("Main: Thread returned %d\n", result);

    sleep(3); 
    return 0;
}