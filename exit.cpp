#include <unistd.h>
#include <stdlib.h>
#include <iostream>
using namespace std;

void cleanup_function() {
    cout << "Executing cleanup function before exit.";
}

int main() {
    atexit(cleanup_function);
    cout << "Program is running. PID: " << getpid();
    // Program is running. PID: 38584Executing cleanup function before exit.
    //  exit(999);
    // 没有刷新用户态缓存，没有执行cleanup_function，无输出
    // _exit(999); 
    abort(); // 产生core文件    
    return 0;
}