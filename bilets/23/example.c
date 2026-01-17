#include <sys/wait.h>
#include <unistd.h>

int main() {
  int a = fork();

  if (a == 0) {
    while (1) {
    }
  } else {
    int status;
    waitpid(a, &status, 0);
  }
}