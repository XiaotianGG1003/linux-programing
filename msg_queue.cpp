#include <sys/msg.h>
#include <unistd.h>
#include <iostream>
#include <string.h>
using namespace std;

struct mymsg {
    long mtype;
    char mtext[100];
};

int main() 
{
    int key = ftok("msg_queue.cpp", 'A');
    int msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid < 0) {
        cerr << "msgget failed" << endl;
        return 1;
    }
    pid_t pid = fork();
    mymsg msg;
    if (pid < 0) {
        cerr << "Fork failed" << endl;
        return 1;
    } else if (pid == 0) {
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello, this is a message queue example.");
        msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        cout << "Message sent from child process." << endl;
        exit(0);
    } else {
        msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0);
        cout << "Message received in parent process: " << msg.mtext << endl;
    }
    msgctl(msgid, IPC_RMID, nullptr);
    return 0;
}