#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

void primes(int* p) __attribute__((noreturn));

void primes(int* p) {
    close(p[1]);
    int first_num = 0, num = 0, n = 0;
    n = read(p[0], &first_num, 4);
    if (n == 0) {
        close(p[0]);
        exit(0);
    }
    printf("prime %d\n", first_num);

    int p_next[2];
    pipe(p_next);
    if (fork() == 0) {
        close(p[0]);
        primes(p_next);
    } else {
        close(p_next[0]);
        while(read(p[0], &num, 4)) {
            if (num % first_num == 0) {
                // drop
                continue;
            } else {
                // write to pipe
                write(p_next[1], &num, 4);
            }
        }
        close(p[0]);
        close(p_next[1]);
        wait(0);
    }
    exit(0);
}

int main(int argc, char* argv[]) {
    int p[2];
    pipe(p);
    int n = 0;

    if (fork() == 0) {
        primes(p);
    } else {
        close(p[0]);
        for(int i = 2; i <= 280; i++) {
            if (n = write(p[1], &i, 4), n != 4) {
                printf("write error, n = %d\n", n);
            }
        }
        close(p[1]);
    }
    wait(0);
    exit(0);
}