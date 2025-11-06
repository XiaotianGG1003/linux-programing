#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <error.h>
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        error(1, 0, "Usage: %s <directory_path>", argv[0]);
    }
    DIR* dirp = opendir(argv[1]);
    if (dirp == nullptr) {
        error(1, errno, "opendir %s failed", argv[1]);
    }
    struct dirent* dir;
    while ((dir = readdir(dirp)) != nullptr) {
        cout << dir->d_ino << " " << (int)dir->d_type << " " << dir->d_name << endl;
    }
    closedir(dirp);
    
    return 0;
}

// int main(int argc, char* argv[]) {
//     if (argc != 2) {
//         error(1, 0, "Usage: %s <directory_path>", argv[0]);
//     }
    
//     char* cwd = getcwd(nullptr, 0);
//     puts(cwd);

//     if (chdir(argv[1]) != 0) {
//         error(1, errno, "chdir to %s failed", argv[1]);
//     }

//     cwd = getcwd(nullptr, 0);
//     puts(cwd);
//     free(cwd);
//     return 0;
// }