#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void on_sigint(int signo) {
  while (true) {
  }
}

int main() {
  struct sigaction sa;

  sa.sa_handler = on_sigint;
  sigfillset(&sa.sa_mask);

  sigaction(SIGINT, &sa, NULL);

  while (1) {
    pause();
  }
}
