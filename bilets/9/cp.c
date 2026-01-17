#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

const int SZ_BUF = 1024;

int write_all(int fd, const char* buf, int size) {
  int written_total = 0;

  while (written_total < size) {
    ssize_t written_now = write(fd, buf + written_total, size - written_total);
    if (written_now < 0) {
      if (errno == EINTR) continue;
      return -1;
    }
    written_total += (int)written_now;
  }

  return 0;
}

int main(int argc, const char* argv[]) {
  if (argc < 3) {
    fprintf(stderr, "usage: %s <src> <dst>\n", argv[0]);
    return 1;
  }

  const char* src = argv[1];
  const char* dst = argv[2];

  int fd_old = open(src, O_RDONLY);
  if (fd_old == -1) {
    perror("error at opening");
    return 1;
  }

  int fd_new = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_new == -1) {
    perror("error at creating");
    close(fd_old);
    return 1;
  }

  char buf[SZ_BUF];
  ssize_t copied_size;

  while ((copied_size = read(fd_old, buf, SZ_BUF)) > 0) {
    if (write_all(fd_new, buf, (int)copied_size) == -1) {
      perror("error at writing");
      close(fd_old);
      close(fd_new);
      return 1;
    }
  }

  if (copied_size == -1) {
    perror("error at reading");
    close(fd_old);
    close(fd_new);
    return 1;
  }

  close(fd_old);
  close(fd_new);
  return 0;
}
