// simple_rm.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s FILE\n", argv[0]);
    return 1;
  }

  if (unlink(argv[1]) == -1) {
    perror("unlink");
    return 1;
  }

  return 0;
}
