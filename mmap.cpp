#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <sys/stat.h>
#include <cstring>
using namespace std;
#define MMAP_SIZE 4096

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <src> <dest>" << endl;
        return 1;
    }
    int srcFd = open(argv[1], O_RDONLY);
    if (srcFd < 0) {
        cerr << "Failed to open source file: " << argv[1] << endl;
        return 1;
    }
    int destFd = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (destFd < 0) {
        cerr << "Failed to open destination file: " << argv[2] << endl;
        return 1;
    }

    // 获取源文件大小
    struct stat srcStat;
    fstat(srcFd, &srcStat);
    off_t srcSize = srcStat.st_size;
    truncate(argv[2], srcSize);

    off_t offset = 0;
    while (offset < srcSize) {
        off_t length = 0;
        if (srcSize - offset < MMAP_SIZE) {
            length = srcSize - offset;
        } else {
            length = MMAP_SIZE;
        }
        void* srcAddr = mmap(nullptr, MMAP_SIZE, PROT_READ, MAP_SHARED, srcFd, offset);
        if (srcAddr == MAP_FAILED) {
            cerr << "mmap failed for source file" << endl;
            break;
        }
        void* destAddr = mmap(nullptr, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, destFd, offset);
        if (destAddr == MAP_FAILED) {
            cerr << "mmap failed for destination file" << endl;
            break;
        }
        // 复制数据
        memcpy(destAddr, srcAddr, length);
        offset += MMAP_SIZE;

        // 解除映射
        int mun1 = munmap(srcAddr, length);
        if (mun1 != 0) {
            cerr << "munmap failed for source file" << endl;
        }
        int mun2 = munmap(destAddr, length);
        if (mun2 != 0) {
            cerr << "munmap failed for destination file" << endl;   
        }
    }
    return 0;
}