#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void list_fds(pid_t pid) {
  char dirpath[PATH_MAX];
  snprintf(dirpath, sizeof(dirpath), "/proc/%d/fd", pid);

  DIR *d = opendir(dirpath);
  if (!d) {
    perror("opendir");
    return;
  }

  struct dirent *de;
  while ((de = readdir(d)) != NULL) {
    if (de->d_name[0] == '.') continue;  // "." и ".."

    char linkpath[PATH_MAX];
    char target[PATH_MAX];

    snprintf(linkpath, sizeof(linkpath), "%s/%s", dirpath, de->d_name);

    ssize_t n = readlink(linkpath, target, sizeof(target) - 1);
    if (n < 0) {
      // FD мог закрыться прямо сейчас — это нормально
      fprintf(stderr, "readlink(%s) failed: %s\n", linkpath, strerror(errno));
      continue;
    }
    target[n] = '\0';

    printf("pid=%d fd=%s -> %s\n", pid, de->d_name, target);
  }

  closedir(d);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
    return 1;
  }
  pid_t pid = (pid_t)atoi(argv[1]);
  list_fds(pid);
  return 0;
}
