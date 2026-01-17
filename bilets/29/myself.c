#include <unistd.h>
#include <signal.h>
int main() { raise(SIGSEGV); }

//pause()