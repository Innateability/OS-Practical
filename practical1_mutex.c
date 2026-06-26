#include <stdio.h>
#include <pthread.h>

#define THREADS 5
#define COUNT 100000

int counter = 0;
pthread_mutex_t mutex;

void* increment_without_mutex(void* arg) {
    for (int i = 0; i < COUNT; i++)
        counter++;
    return NULL;
}

void* increment_with_mutex(void* arg) {
    for (int i = 0; i < COUNT; i++) {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[THREADS];

    printf("WITHOUT MUTEX\n");
    counter = 0;

    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, increment_without_mutex, NULL);

    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("Counter = %d\n", counter);

    printf("\nWITH MUTEX\n");

    counter = 0;
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);

    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    pthread_mutex_destroy(&mutex);

    printf("Counter = %d\n", counter);

    return 0;
}