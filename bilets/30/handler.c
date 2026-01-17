#include <signal.h>
#include <unistd.h>

int* p = NULL;

void handler(int num) { write(1, "i never die", 11); }

int main() {
  signal(SIGSEGV, handler);
  *p = -1;
}



