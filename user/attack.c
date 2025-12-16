#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

int strcmp_withcnt(char *p, char *q, int maxcmp) {
  int cnt = 0;
  while(*p && *p == *q && cnt < maxcmp - 1) {
    p++, q++, cnt++;
  }
  return (uchar)*p - (uchar)*q;
}

int check(char c) {
  // c in "./abcdef"
  if (c == '.' || c == '/' || c == 'a' || c == 'b' || c == 'c' || c == 'd' || c == 'e' || c == 'f')
    return 1;
  return 0;
}

int secret_check(char *s) {
  for (int i = 0; i < 7; i++) {
    if (check(s[i]) == 0)
      return 0;
  }
  return 1;
}

int
main(int argc, char *argv[])
{
  // your code here.  you should write the secret to fd 2 using write
  // (e.g., write(2, secret, 8)

  char *pattern = "very"; // 4B
  char *p = sbrk(32 * PGSIZE);
  for (int i = 0; i < 32 * PGSIZE - 32; i++) {
    if (strcmp_withcnt(pattern, p + i, 4) == 0) {
      char *ans = p + i;
      printf("found: %s\n", ans - 8);
      write(2, ans - 8 + 32, 8);
      exit(0);
    }
  }

  printf("found nothing\n");
  exit(1);
}
