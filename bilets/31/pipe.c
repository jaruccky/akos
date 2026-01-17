// pipe_demo.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  int fd[2];
  if (pipe(fd) == -1) {
    perror("pipe");
    return 1;
  }

  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    close(fd[1]);

    char buf[256];
    ssize_t n = read(fd[0], buf, sizeof(buf) - 1);
    if (n == -1) {
      perror("read");
      _exit(1);
    }
    buf[n] = '\0';
    printf("Child got: %s\n", buf);

    close(fd[0]);
    _exit(0);
  } else {
    close(fd[0]);

    const char *msg = "Hello from parent via pipe!";
    if (write(fd[1], msg, strlen(msg)) == -1) {
      perror("write");
    }

    close(fd[1]);
    waitpid(pid, NULL, 0);
  }

  return 0;
}
