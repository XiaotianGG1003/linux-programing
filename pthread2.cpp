#include<iostream>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
using namespace std;

void cleanup(void* arg) {
    char *str = (char *)arg;
    printf("%s\n", str);
}

void* start_routine(void* args) {
    pthread_cleanup_push(cleanup, (void*)"first");
    pthread_cleanup_push(cleanup, (void*)"second");
    pthread_cleanup_push(cleanup, (void*)"third");

    pthread_cleanup_pop(0); 
    // sleep(1);
    // return nullptr;
    pthread_exit(NULL); // 线程退出，执行清理函数
    // for (;;) {
    //     pthread_testcancel(); // 设置取消点
    // }

    pthread_cleanup_pop(1); // 非0 执行清理函数
    pthread_cleanup_pop(0); // 不执行清理函数
    
    return nullptr;
    // pthread_cleanup_pop(0);     
}

int main() {
    
    pthread_t tid;
    int err;
    err = pthread_create(&tid, nullptr, start_routine, nullptr);
    if (err != 0) {
        cerr << "Failed to create thread: " << strerror(err) << endl;
        return -1;
    }

    err = pthread_cancel(tid); // 取消线程
 
    err = pthread_join(tid, nullptr); // 等待线程结束
    if (err != 0) {
        cerr << "Failed to join thread: " << strerror(err) << endl;
        return -1;
    }
    return 0;
}