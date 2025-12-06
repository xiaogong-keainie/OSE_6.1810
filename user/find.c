#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char* filename(char *path) {
    int p = 0;
    while(path[p] != '\0') {
        p++;
    }
    while(path[p] != '/') {
        p--;
    }
    p++;
    return &path[p];
}

void find(char* path, char* pattern) {
    char buf[512], *p;
    int fd = 0;
    struct dirent de;
    struct stat st;

    if ((fd = open(path, 0)) < 0) {
        printf("find: cannot open %s\n", path);
        return;
    }
    if (fstat(fd, &st)) {
        printf("find: cannot stat %s\n", path);
        close(fd);
        return;
    }

    switch (st.type) {
    case T_DEVICE:
    case T_FILE:
        if (strcmp(filename(path), pattern) == 0) {
            printf("%s\n", path);
        }
        break;
    case T_DIR:
        if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf) {
            printf("find: directory too long\n");
            break;
        }

        strcpy(buf, path);
        p = buf + strlen(buf);
        *p++ = '/';

        while(read(fd, &de, sizeof(de)) == sizeof(de)) {
            if (de.inum == 0 || !strcmp(de.name, ".") || !strcmp(de.name, "..")) {
                continue;
            }

            memmove(p, de.name, DIRSIZ);
            p[DIRSIZ] = '\0';
            find(buf, pattern);
        }
        break;
    }
    close(fd);
}

int main(int argc, char* argv[]) {
    if (argc <= 2) {
        printf("error: need more args\n");
        exit(-1);
    }
    find(argv[1], argv[2]);
    exit(0);
}