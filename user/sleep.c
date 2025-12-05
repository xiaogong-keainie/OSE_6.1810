#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char* argv[]) {
    if (argc <= 1) {
        printf("error: missing arg\n");
        exit(-1);
    }

    int ticks = atoi(argv[1]);
    sleep(ticks);
    exit(0);
} 