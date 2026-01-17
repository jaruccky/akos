#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const int SZ_BUF = 1024;

int write_all(int fd, const char* buf, int size) {
  int written_total = 0;

  while (written_total < n) {
    int written_now = write(fd, buf + written_total, size - written_total);
    if (written_now < 0) {
      return -1;
    }
    written_total += written_now;
  }

  return 0;
}

int main(int argc, const char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s <file>\n", argv[0]);
    return 1;
  }

  const char* name = argv[1];

  int fd = open(name, O_WRONLY | O_CREAT, 0644);
  if (fd == -1) {
    perror("error at creating");
    return 1;
  }

  char buf[SZ_BUF];
  ssize_t copied_size;

  while ((copied_size = read(0, buf, SZ_BUF)) > 0) {
    if (write_all(fd, buf, copied_size) == -1) {
      perror("error at writing in file");
      close(fd);
      return 1;
    }
    if (write_all(1, buf, copied_size) == -1) {
      perror("error at writing in stdout");
      close(fd);
      return 1;
    }
  }

  if (copied_size == -1) {
    perror("error at reading");
    close(fd);
    return 1;
  }

  close(fd);
  return 0;
}
