#include "kernel/types.h"
#include "user/user.h"

#define MAXARGS 10

int split(char *text, char *strs[], char sep) {
    int word_num = 0, offset = 0;
    strs[word_num] = malloc(128);
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            strs[word_num][offset] = 0;

            while (text[i + 1] == ' ') {
                i++;
            }

            word_num++;
            strs[word_num] = malloc(128);
            offset = 0;
        } else {
            strs[word_num][offset] = text[i];
            offset++;
        }
    }
    strs[word_num][offset] = 0;
    strs[word_num + 1] = 0;
    return word_num;
}

int main(int argc, char *argv[]) {
    if (argc <= 1) {
        printf("usage: xargs <command> <options>\n");
        exit(1);
    }
    char *nargv[MAXARGS];
    int i;
    for (i = 1; i < argc; i++) {
        nargv[i - 1] = argv[i];
    }

    char buf[512];
    while (*gets(buf, 511)) {
        int len = strlen(buf);
        if (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r'))
            buf[len-1] = '\0';
        split(buf, &nargv[i - 1], ' ');
        // printf("split ok\n");
        // for (int j = 0; j < MAXARGS; j++) {
        //     if (nargv[j] == 0)
        //         break;
        //     printf("%s\n", nargv[j]);
        // }
        if (fork() == 0) {
            exec(nargv[0], nargv);
            exit(-1);
        } else {
            wait(0);
        }
    }
    exit(0);
}