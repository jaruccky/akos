#include <dirent.h>
#include <grp.h>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

void print_permissions(mode_t mode) {
  char perm[11];

  perm[0] = S_ISDIR(mode) ? 'd' : S_ISLNK(mode) ? 'l' : '-';

  perm[1] = (mode & S_IRUSR) ? 'r' : '-';
  perm[2] = (mode & S_IWUSR) ? 'w' : '-';
  perm[3] = (mode & S_IXUSR) ? 'x' : '-';

  perm[4] = (mode & S_IRGRP) ? 'r' : '-';
  perm[5] = (mode & S_IWGRP) ? 'w' : '-';
  perm[6] = (mode & S_IXGRP) ? 'x' : '-';

  perm[7] = (mode & S_IROTH) ? 'r' : '-';
  perm[8] = (mode & S_IWOTH) ? 'w' : '-';
  perm[9] = (mode & S_IXOTH) ? 'x' : '-';

  perm[10] = '\0';

  printf("%s ", perm);
}

void print_entry(const char* filename, const struct stat* st) {
  // права
  print_permissions(st->st_mode);

  // число ссылок
  printf("%2lu ", (unsigned long)st->st_nlink);

  // владелец
  struct passwd* pw = getpwuid(st->st_uid);
  printf("%-8s ", pw ? pw->pw_name : "unknown");

  // группа
  struct group* gr = getgrgid(st->st_gid);
  printf("%-8s ", gr ? gr->gr_name : "unknown");

  // размер
  printf("%8ld ", (long)st->st_size);

  // время
  char timebuf[64];
  struct tm* tm_info = localtime(&st->st_mtime);
  strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", tm_info);
  printf("%s ", timebuf);

  // имя
  printf("%s\n", filename);
}

int main(int argc, char* argv[]) {
  const char* path = argc > 1 ? argv[1] : ".";
  DIR* dir = opendir(path);

  if (dir == NULL) {
    perror("error opening directory");
    return 1;
  }

  struct dirent* entry;

  while ((entry = readdir(dir)) != NULL) {
    char fullpath[PATH_MAX];
    snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);

    struct stat st;

    /*
    // with fstatat
    int dfd = dirfd(dir);
    if (dfd == -1) {
      perror("dirfd");
      break;
    }
    if (fstatat(dfd, entry->d_name, &st, AT_SYMLINK_NOFOLLOW) == -1) {
      perror("fstatat");
      continue;
    }
    */
    
    if (lstat(fullpath, &st) == -1) {
      perror("lstat");
      continue;
    }

    print_entry(entry->d_name, &st);
  }

  closedir(dir);
  return 0;
}
