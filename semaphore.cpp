#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <iostream>
using namespace std;
#define SHM_KEY 0x1234  // 定义共享内存键值
#define SHM_SIZE 1024  // 定义共享内存大小
const int N = 100000;

void sem_p(int semid) {
    struct sembuf p = {0, -1, SEM_UNDO};
    semop(semid, &p, 1);
}

void sem_v(int semid) {
    struct sembuf v = {0, 1, SEM_UNDO};
    semop(semid, &v, 1);
}

int main()
{
    int key_t = ftok("/semaphore.cpp", 'S');
    // Create semaphore
    int semid = semget(key_t, 1, IPC_CREAT | 0666);
    if (semid < 0) {
        cerr << "semget failed" << endl;
        return 1;
    }
    // Initialize semaphore to 1
    semctl(semid, 0, SETVAL, 1);

    int shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        cerr << "shmget failed" << endl;
        return 1;
    }
    int* shm_addr = (int *)shmat(shmid, nullptr, 0);
    shm_addr[0] = 0;

    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Fork failed" << endl;
        return 1;
    } else if (pid == 0) {
        for (int i = 0; i < N; i++) {
            sem_p(semid);
            shm_addr[0]++;
            sem_v(semid);
        }
        exit(0);
    } else {
        for (int i = 0; i < N; i++) {
            sem_p(semid);
            shm_addr[0]++;
            sem_v(semid);
        }
        wait(nullptr);
        cout << "Final value: " << shm_addr[0] << endl;
    } 
    shmdt(shm_addr);
    shmctl(shmid, IPC_RMID, nullptr);
    semctl(semid, 0, IPC_RMID);
    return 0;
}