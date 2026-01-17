#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define FTOK_PATH "/tmp"
#define FTOK_PROJ_ID 'A'
#define SHM_SIZE 4096

typedef struct {
  int ready;
  char msg[256];
} shm_data_t;

int main() {
  key_t key = ftok(FTOK_PATH, FTOK_PROJ_ID);
  if (key == -1) {
    perror("ftok");
    return 1;
  }

  int shmid = shmget(key, SHM_SIZE, IPC_CREAT | 0666);
  if (shmid == -1) {
    perror("shmget");
    return 1;
  }

  shm_data_t *data = (shm_data_t *)shmat(shmid, NULL, 0);
  if (data == (void *)-1) {
    perror("shmat");
    return 1;
  }

  data->ready = 0;
  snprintf(data->msg, sizeof(data->msg),
           "Hello from System V writer (ftok)! PID=%d", getpid());
  data->ready = 1;

  printf("writer_sysv_ftok: sent: %s\n", data->msg);

  sleep(10);

  if (shmdt(data) == -1) {
    perror("shmdt");
    return 1;
  }

  // сегмент не удаляем — пусть reader сделает shmctl(IPC_RMID)
  return 0;
}
