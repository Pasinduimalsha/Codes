/*
 * INITIALIZATION ROUTINE - pthread_once
 * Ensures a function runs exactly ONCE, even when called from multiple threads.
 * The first thread to reach it executes the init; others block until it's done.
 */
#include <pthread.h>   /* pthread_once, pthread_create, pthread_join */
#include <stdio.h>     /* printf */

/* Control object - must be statically initialized with PTHREAD_ONCE_INIT */
pthread_once_t once_control = PTHREAD_ONCE_INIT;

/* This function will run only once, no matter how many threads call pthread_once */
void init_global_data(void) {
    printf("--- Initializing shared resources (only happens ONCE) ---\n");
}

void *worker(void *arg) {
    /* Every thread calls this, but only the first one to arrive actually runs
     * init_global_data. Others block until it completes, then skip. */
    pthread_once(&once_control, init_global_data);

    printf("Worker thread is now starting its task...\n");
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Declare: pthread_once_t once_control = PTHREAD_ONCE_INIT;
 * 2. Write your init function: void my_init(void) { ... }
 * 3. In each thread that needs the init: pthread_once(&once_control, my_init);
 * 4. Only the first thread runs my_init; others wait and then continue.
 *
 * USE WHEN: Multiple threads need the same one-time setup (open a file, init
 * a library, allocate shared data). Without pthread_once, you'd need a mutex
 * and a flag - this is the standard, race-free way.
 */
