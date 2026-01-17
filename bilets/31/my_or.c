// mypipe.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

static void die(const char *msg) {
  perror(msg);
  exit(1);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s prog1 prog2\n", argv[0]);
    return 2;
  }

  char *prog1 = argv[1];
  char *prog2 = argv[2];

  int p[2];
  if (pipe(p) == -1) die("pipe");

  pid_t pid1 = fork();
  if (pid1 == -1) die("fork");

  if (pid1 == 0) {
    // Первый процесс: stdout -> pipe write
    dup2(p[1], 1);
    close(p[0]);
    close(p[1]);

    execlp(prog1, prog1, NULL);
    die("execlp prog1");
  }

  pid_t pid2 = fork();
  if (pid2 == -1) die("fork");

  if (pid2 == 0) {
    // Второй процесс: stdin <- pipe read
    dup2(p[0], 0);
    close(p[0]);
    close(p[1]);

    execlp(prog2, prog2, (char *)NULL);
    die("execlp prog2");
  }

  // Родитель
  close(p[0]);
  close(p[1]);

  waitpid(pid1, NULL, 0);
  waitpid(pid2, NULL, 0);

  return 0;
}
