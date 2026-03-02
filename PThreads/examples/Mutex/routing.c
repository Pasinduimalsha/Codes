/*
 * MUTEX (Mutual Exclusion) - Protecting shared data from race conditions.
 * Two threads increment a shared counter. Without a mutex, the final value
 * would be wrong (lost updates). With a mutex, only one thread can access
 * the critical section at a time.
 */
#include <pthread.h>   /* pthread_mutex_*, pthread_create, pthread_join */
#include <stdio.h>     /* printf */
#include <stdlib.h>    /* malloc, free - not used but common with mutex code */

/* 1. Declare the mutex and shared data - shared by all threads */
pthread_mutex_t lock;
int shared_counter = 0;

void *increment_counter(void *arg) {
    for (int i = 0; i < 10000; i++) {
        /* 2. LOCK: Wait for exclusive access (block until we get it) */
        pthread_mutex_lock(&lock);

        /* --- CRITICAL SECTION START ---
         * Only one thread can be here at a time. shared_counter++ is actually
         * read-modify-write: read, add 1, write. Without lock, two threads can
         * read the same value, both add 1, both write - one update is lost. */
        shared_counter++;
        /* --- CRITICAL SECTION END --- */

        /* 3. UNLOCK: Release the mutex so another thread can enter */
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void) {
    pthread_t thread1, thread2;

    /* 4. INIT: Create the mutex with default attributes (NULL) */
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed\n");
        return 1;
    }

    pthread_create(&thread1, NULL, increment_counter, NULL);
    pthread_create(&thread2, NULL, increment_counter, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    /* Expected: 20000 (each thread adds 10000). Without mutex, often less! */
    printf("Final Counter Value: %d\n", shared_counter);

    /* 5. DESTROY: Free mutex resources when done */
    pthread_mutex_destroy(&lock);

    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Declare: pthread_mutex_t lock;

 * 2. Init (before creating threads): pthread_mutex_init(&lock, NULL);
 *
 * 3. In thread, around critical section:
 *    pthread_mutex_lock(&lock);
 *    // ... access shared data ...
 *    pthread_mutex_unlock(&lock);
 *
 * 4. Destroy (after all threads joined): pthread_mutex_destroy(&lock);
 *
 * RACE CONDITION: shared_counter++ is actually (read, add 1, write). Two
 * threads can both read 5, both write 6 - we lost one increment. The mutex
 * ensures only one thread does the read-modify-write at a time.
 */
