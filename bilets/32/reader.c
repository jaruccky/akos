// reader.c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/myfifo"

int main(void) {
  if (mkfifo(FIFO_PATH, 0666) == -1) {
  }

  printf("Reader: waiting for writer...\n");

  int fd = open(FIFO_PATH, O_RDONLY);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  printf("Reader: FIFO opened, reading...\n");

  char buf[256];
  ssize_t n;

  while ((n = read(fd, buf, sizeof(buf) - 1)) > 0) {
    buf[n] = '\0';
    printf("Reader got: %s", buf);
    fflush(stdout);
  }

  printf("\nReader: writer closed FIFO (EOF)\n");

  close(fd);
  return 0;
}
