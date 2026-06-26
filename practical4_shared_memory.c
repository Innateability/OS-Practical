#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {

    key_t key = ftok(".", 65);

    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    char *shared_memory = (char *)shmat(shmid, NULL, 0);

    pid_t pid = fork();

    if (pid == 0) {

        sleep(1);

        printf("Child Process Read: %s\n", shared_memory);

        shmdt(shared_memory);

    } else {

        strcpy(shared_memory, "Hello from Parent Process using Shared Memory!");

        printf("Parent Process Wrote Data.\n");

        wait(NULL);

        shmdt(shared_memory);

        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}