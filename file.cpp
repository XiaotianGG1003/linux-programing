#include <fcntl.h>
#include <unistd.h>
#include <iostream>
#include <sys/stat.h>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }
    int fd = open(argv[1], O_RDWR | O_CREAT | O_APPEND, 0666);
    if (fd < 0) {
        cerr << "Failed to open file: " << argv[1] << endl;
        return 1;
    }
    cout << "File opened successfully, fd: " << fd << endl;
    // 获取文件状态
    struct stat* fileInfo = new struct stat();
    fstat(fd, fileInfo);
    // 获取文件大小
    off_t fileSize = fileInfo->st_size;
    cout << "File size: " << fileSize << " bytes" << endl;
    // 读取文件内容
    char* buf = new char[1024];
    read(fd, buf, fileSize);
    cout << buf << endl;

    string data = "追加的内容";
    write(fd, data.c_str(), data.size());
    // 文件偏移量重置到文件开头
    lseek(fd, 0, SEEK_SET);
    // 获取文件更新后的状态
    fstat(fd, fileInfo);
    read(fd, buf, fileInfo->st_size);
    cout << buf << endl;

    close(fd);
    delete[] buf;
    delete fileInfo;
    return 0;
}   