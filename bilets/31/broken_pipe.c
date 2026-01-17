// broken_pipe_demo.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
void handler(int num) { write(1, "sigpipe\n", 8); }
int main(void) {
  signal(SIGPIPE, handler);
  int fd[2];
  if (pipe(fd) == -1) {
    perror("pipe");
    return 1;
  }

  close(fd[0]);
  ssize_t r = write(fd[1], "X", 1);
  if (r == -1) {
    perror("write");
  }
  close(fd[1]);
  return 0;
}
