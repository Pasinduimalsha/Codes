/*
 * pthread_once(once_control, init_routine)
 *
 * Executes init_routine exactly ONCE in the process. The first call by any
 * thread runs init_routine (no parameters). Subsequent calls have no effect.
 *
 * once_control must be initialized: pthread_once_t once_control = PTHREAD_ONCE_INIT;
 */
#include <pthread.h>
#include <stdio.h>

pthread_once_t once_control = PTHREAD_ONCE_INIT;

void init_routine(void) {
    printf("init_routine: Running ONCE (first thread to call pthread_once)\n");
}

void* thread_func(void* arg) {
    long id = (long)arg;
    printf("Thread %ld: calling pthread_once...\n", id);
    pthread_once(&once_control, init_routine);
    printf("Thread %ld: past pthread_once\n", id);
    return NULL;
}

int main(void) {
    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, thread_func, (void*)1L);
    pthread_create(&t2, NULL, thread_func, (void*)2L);
    pthread_create(&t3, NULL, thread_func, (void*)3L);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Main: All threads done. init_routine ran exactly once.\n");
    return 0;
}
