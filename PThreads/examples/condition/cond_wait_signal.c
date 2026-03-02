/*
 * Full example: Condition variable with pthread_cond_wait and pthread_cond_signal.
 * Demonstrates init/destroy in a real wait-signal pattern.
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t mutex;
pthread_cond_t cond;
int ready = 0;

void* waiter(void* arg) {
    pthread_mutex_lock(&mutex);
    while (!ready) {
        printf("Waiter: sleeping until signaled...\n");
        pthread_cond_wait(&cond, &mutex);
    }
    printf("Waiter: woke up!\n");
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void* signaller(void* arg) {
    sleep(1);
    pthread_mutex_lock(&mutex);
    ready = 1;
    printf("Signaller: signaling waiter\n");
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    pthread_create(&t1, NULL, waiter, NULL);
    pthread_create(&t2, NULL, signaller, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&mutex);

    printf("Main: done.\n");
    return 0;
}
