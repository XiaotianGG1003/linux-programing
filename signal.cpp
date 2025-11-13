#include <iostream>
#include <signal.h>
using namespace std;

void handle(int signum) {
    switch(signum) {
        case SIGINT:
            cout << "Caught SIGINT (Ctrl+C)." << endl;  
            break;
        case SIGTSTP:
            cout << "Caught SIGTSTP (Ctrl+Z)." << endl;
            break;
        case SIGKILL:
            cout << "Caught SIGKILL." << endl;
            break;
        default:
            cout << "Caught signal " << signum << endl;
    }
}

int main()
{
    if (signal(SIGINT, handle) == SIG_ERR) {
        cerr << "Error setting signal handler for SIGINT" << endl;
        return 1;
    }
    if (signal(SIGTSTP, handle) == SIG_ERR) {
        cerr << "Error setting signal handler for SIGTSTP" << endl;
        return 1;
    }
    if (signal(SIGQUIT, handle) == SIG_ERR) {
        cerr << "Error setting signal handler for SIGQUIT" << endl;
        return 1;
    }
    // Note: SIGKILL cannot be caught or ignored, so this is just for demonstration
    if (signal(SIGKILL, handle) == SIG_ERR) {
        cerr << "Error setting signal handler for SIGKILL" << endl;
    }
    cout << "Process ID: " << getpid() << endl;
    while (true) {
        // Keep the program running to catch signals
    }
    return 0;
}