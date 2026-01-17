// writer.c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/myfifo"

int main(void) {
  if (mkfifo(FIFO_PATH, 0666) == -1) {
  }

  printf("Writer: waiting for reader...\n");

  int fd = open(FIFO_PATH, O_WRONLY);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  printf("Writer: FIFO opened, type messages (Ctrl+D to exit)\n");

  char line[256];

  while (read(1, line, sizeof(line)) != -1) {
    size_t len = strlen(line);

    if (write(fd, line, len) == -1) {
      perror("write");
      break;
    }
  }

  printf("\nWriter: exiting\n");

  close(fd);
  return 0;
}
