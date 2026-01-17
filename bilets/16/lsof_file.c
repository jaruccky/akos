#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int is_number_str(const char *s) {
  for (; *s; s++)
    if (*s < '0' || *s > '9') return 0;
  return 1;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s </path/to/file>\n", argv[0]);
    return 1;
  }

  const char *path = argv[1];
  struct stat st_target;
  if (stat(path, &st_target) != 0) {
    perror("stat(target)");
    return 1;
  }

  DIR *proc = opendir("/proc");
  if (!proc) {
    perror("opendir(/proc)");
    return 1;
  }

  struct dirent *pde;
  while ((pde = readdir(proc)) != NULL) {
    if (!is_number_str(pde->d_name)) continue;

    char fddir[PATH_MAX];
    snprintf(fddir, sizeof(fddir), "/proc/%s/fd", pde->d_name);

    DIR *fd = opendir(fddir);
    if (!fd) continue;  // нет прав или процесс исчез

    struct dirent *fde;
    while ((fde = readdir(fd)) != NULL) {
      if (fde->d_name[0] == '.') continue;

      char fdpath[PATH_MAX];
      snprintf(fdpath, sizeof(fdpath), "%s/%s", fddir, fde->d_name);

      struct stat st_fd;
      if (stat(fdpath, &st_fd) != 0) continue;  // могло исчезнуть

      if (st_fd.st_ino == st_target.st_ino &&
          st_fd.st_dev == st_target.st_dev) {
        printf("pid=%s holds %s (fd=%s)\n", pde->d_name, path, fde->d_name);
      }
    }

    closedir(fd);
  }

  closedir(proc);
  return 0;
}
