#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define THREADS 5
#define COUNT 100000

int counter = 0;
sem_t semaphore;

void* increment(void* arg) {
    for (int i = 0; i < COUNT; i++) {
        sem_wait(&semaphore);
        counter++;
        sem_post(&semaphore);
    }
    return NULL;
}

int main() {
    pthread_t threads[THREADS];

    sem_init(&semaphore, 0, 1);

    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, increment, NULL);

    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("Counter using Semaphore = %d\n", counter);

    printf("\nComparison:\n");
    printf("Mutex allows one thread at a time.\n");
    printf("Semaphore can allow one or more threads depending on its value.\n");
    printf("This program uses a binary semaphore (value = 1).\n");

    sem_destroy(&semaphore);

    return 0;
}