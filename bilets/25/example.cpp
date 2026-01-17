#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  pid_t pid = fork();

  if (pid < 0) {
    perror("fork");
    return 1;
  }

  if (pid == 0) {
    char *argv[] = {"env", NULL};

    char *envp[] = {"MYVAR=Hello_from_execve", "PATH=/usr/bin:/bin", NULL};

    execve("/usr/bin/env", argv, envp);

    perror("execve");
    _exit(127);
  }

  int status;
  waitpid(pid, &status, 0);

  printf("Child finished\n");
  return 0;
}
