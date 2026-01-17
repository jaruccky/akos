#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void print_ids(const char *msg) {
  printf("%s: uid=%d, euid=%d\n", msg, getuid(), geteuid());
}

int main() {
  print_ids("Start");

  if (seteuid(1000) == -1) {
    printf("seteuid(1000) failed: %s\n", strerror(errno));
  } else {
    print_ids("After seteuid(1000)");
  }

  if (seteuid(0) == -1) {
    printf("seteuid(0) failed: %s\n", strerror(errno));
  } else {
    print_ids("After seteuid(0)");
  }

  if (setuid(1000) == -1) {
    printf("setuid(1000) failed: %s\n", strerror(errno));
  } else {
    print_ids("After setuid(1000)");
  }

  if (seteuid(0) == -1) {
    printf("seteuid(0) after setuid failed: %s\n", strerror(errno));
  } else {
    print_ids("After seteuid(0) after setuid");
  }

  return 0;
}
