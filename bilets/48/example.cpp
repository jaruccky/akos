#include <errno.h>
#include <stdio.h>

static long sys_execve(const char *path, char *const argv[],
                       char *const envp[]) {
  long ret;

  __asm__ volatile(
      "syscall"
      : "=a"(ret)               // ret <- rax
      : "a"(59),                // rax = 59 (SYS_execve)
        "D"(path),              // rdi = path
        "S"(argv),              // rsi = argv
        "d"(envp)               // rdx = envp
      : "rcx", "r11", "memory"  // syscall портит rcx,r11; + memory barrier
  );

  return ret;
}

int main(void) {
  const char *path = "/bin/echo";
  char *const argv[] = {"echo", "hello from execve syscall", NULL};
  char *const envp[] = {NULL};

  long r = sys_execve(path, argv, envp);

  errno = (int)(-r);
  perror("execve syscall failed");
  return 1;
}
