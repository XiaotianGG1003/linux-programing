#include <sys/shm.h>
#include <iostream>
#include <string.h>
using namespace std;
#define SHM_KEY 0x1234  // 定义共享内存键值
#define SHM_SIZE 1024  // 定义共享内存大小

int main(int argc, char* argv[])
{
    int shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        cerr << "shmget failed" << endl;
        return 1;
    }
    
    char* shm_addr = (char *)shmat(shmid, nullptr, 0);
    if (argc == 2) {
        strcpy(shm_addr + strlen(shm_addr), argv[1]);
        cout << "Written to shared memory: " << argv[1] << endl;
        shmid_ds buf;
        shmctl(shmid, IPC_STAT, &buf);
        printf("cuid = %d, perm = %o, size = %lu nattch = %lu\n",
            buf.shm_perm.cuid, buf.shm_perm.mode, buf.shm_segsz, buf.shm_nattch);
        shmdt(shm_addr);
        return 0;
    } else {
        cout << "Read from shared memory: " << shm_addr << endl;
        shmctl(shmid, IPC_RMID, nullptr);
    }
    return 0;
}