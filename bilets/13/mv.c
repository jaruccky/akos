#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s SRC DST\n", argv[0]);
    return 1;
  }

  const char *src = argv[1];
  const char *dst = argv[2];

  if (link(src, dst) == -1) {
    perror("link");
    return 1;
  }

  if (unlink(src) == -1) {
    perror("unlink");

    unlink(dst);

    return 1;
  }

  return 0;
}
