#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char* argv[]) {
    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);
    char buf[512];
    int n = 0;

    if (fork() == 0) {
        close(p1[1]);
        close(p2[0]);
        if (n = read(p1[0], buf, 1), n != 1) {
            printf("ping error(read error)\n");
            exit(1);
        }
        close(p1[0]);
        printf("%d: received ping\n", getpid());
        if (n = write(p2[1], "ping pong", 1), n != 1) {
            printf("pong error(write error)\n");
            exit(1);
        }
        close(p2[1]);
        exit(0);
    } else {
        close(p1[0]);
        close(p2[1]);
        if (n = write(p1[1], "ping pong", 1), n != 1) {
            printf("ping error(write error)\n");
            exit(1);
        }
        close(p1[1]);
        if (n = read(p2[0], buf, 1), n != 1) {
            printf("pong error(read error\n");
            exit(1);
        }
        close(p2[0]);
        printf("%d: received pong\n", getpid());
        exit(0);
    }
}