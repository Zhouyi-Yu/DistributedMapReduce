#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <errno.h> // For perror and errno

int main(int argc, char *argv[]) {
    struct stat sb;

    // Check if a file path is provided as a command-line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filepath>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Call stat() to get file information
    if (stat(argv[1], &sb) == -1) {
        perror("Error calling stat"); // Print error message if stat fails
        exit(EXIT_FAILURE);
    }

    printf("Information for file: %s\n", argv[1]);
    printf("-----------------------------------\n");
    printf("File size: \t\t%lld bytes\n", (long long)sb.st_size);
    printf("Number of links: \t%ld\n", (long)sb.st_nlink);
    printf("Inode number: \t\t%lld\n", (long long)sb.st_ino);
    printf("Device ID: \t\t%lld\n", (long long)sb.st_dev);
    printf("User ID of owner: \t%ld\n", (long)sb.st_uid);
    printf("Group ID of owner: \t%ld\n", (long)sb.st_gid);
    printf("Last access time: \t%s", ctime(&sb.st_atime));
    printf("Last modification time: %s", ctime(&sb.st_mtime));
    printf("Last status change time: %s", ctime(&sb.st_ctime));

    // Print file type and permissions
    printf("File type: \t\t");
    switch (sb.st_mode & S_IFMT) {
        case S_IFBLK:  printf("block device\n");        break;
        case S_IFCHR:  printf("character device\n");    break;
        case S_IFDIR:  printf("directory\n");           break;
        case S_IFIFO:  printf("FIFO/pipe\n");           break;
        case S_IFLNK:  printf("symlink\n");             break;
        case S_IFREG:  printf("regular file\n");        break;
        case S_IFSOCK: printf("socket\n");              break;
        default:       printf("unknown?\n");            break;
    }

    printf("Permissions: \t\t");
    printf((S_ISDIR(sb.st_mode)) ? "d" : "-");
    printf((sb.st_mode & S_IRUSR) ? "r" : "-");
    printf((sb.st_mode & S_IWUSR) ? "w" : "-");
    printf((sb.st_mode & S_IXUSR) ? "x" : "-");
    printf((sb.st_mode & S_IRGRP) ? "r" : "-");
    printf((sb.st_mode & S_IWGRP) ? "w" : "-");
    printf((sb.st_mode & S_IXGRP) ? "x" : "-");
    printf((sb.st_mode & S_IROTH) ? "r" : "-");
    printf((sb.st_mode & S_IWOTH) ? "w" : "-");
    printf((sb.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");

    return 0;
}