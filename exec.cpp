#include <unistd.h>
#include <iostream>
using namespace std;

char* env[] = { (char*)"PATH=/home/xiaotiangg/c++/build", nullptr };
char* argv[] = { (char*)"./test", (char*)"arg1", (char*)"arg2", nullptr };

int main() {
    // execl("/bin/ls", "ls", "-l", "/home", nullptr);
    // execlp("build/test", "./test", "arg1", "arg2", nullptr);
    // execle("build/test", "./test", "arg1", "arg2", nullptr, env);
    cout << getpid() << endl;
    execvpe("build/test", argv, env);
    return 0;    
}