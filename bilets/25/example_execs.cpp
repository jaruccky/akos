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
    // execl: путь + список аргументов.
    // ------------------------------------------------------------
    // execl("/bin/echo", "echo", "Hello", "execl", NULL);

    // execlp: поиск по PATH + список аргументов.
    // ------------------------------------------------------------
    // execlp("echo", "echo", "Hello", "execlp", NULL);

    // ------------------------------------------------------------
    // execle: путь + список аргументов + envp.
    // ------------------------------------------------------------
    // char *envp_le[] = {"MYVAR=Hi_from_execle", NULL};
    // execle("/usr/bin/env", "env", NULL, envp_le);

    // ------------------------------------------------------------
    // execv: путь + argv (env как у текущего процесса).
    // ------------------------------------------------------------
    // char *argv_v[] = {"echo", "Hello", "execv", NULL};
    // execv("/bin/echo", argv_v);

    // ------------------------------------------------------------
    // execvp: поиск по PATH + argv.
    // ------------------------------------------------------------
    // char *argv_vp[] = {"echo", "Hello", "execvp", NULL};
    // execvp("echo", argv_vp);

    // ------------------------------------------------------------
    // execve: путь + argv + envp (база).
    // ------------------------------------------------------------
    // char *argv_ve[] = {"env", NULL};
    // char *envp_ve[] = {
    //     "MYVAR=Hello_from_execve",
    //     "PATH=/usr/bin:/bin",
    //     NULL
    // };
    // execve("/usr/bin/env", argv_ve, envp_ve);

    // ------------------------------------------------------------
    // execvpe: поиск по PATH + argv + envp.
    // (GNU-расширение, не в чистом POSIX)
    // ------------------------------------------------------------
    // char *argv_vpe[] = {"env", NULL};
    // char *envp_vpe[] = {
    //     "MYVAR=Hello_from_execvpe",
    //     "PATH=/usr/bin:/bin",
    //     NULL
    // };
    // execvpe("env", argv_vpe, envp_vpe);

    perror("exec");
    _exit(127);
  }

  int status = 0;
  waitpid(pid, &status, 0);

  return 0;
}
