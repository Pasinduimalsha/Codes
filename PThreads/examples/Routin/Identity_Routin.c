/*
 * IDENTITY ROUTINE - pthread_self and pthread_equal
 * Each thread can get its own ID (pthread_self) and compare it to others
 * (pthread_equal) to check "am I the main thread?" or "am I thread X?"
 */
#include <pthread.h>   /* pthread_self, pthread_equal, pthread_create, pthread_join */
#include <stdio.h>     /* printf */

pthread_t master_id;   /* Store the main thread's ID for comparison */

void *check_identity(void *arg) {
    pthread_t my_id = pthread_self();  /* Get this thread's unique ID */

    /* Compare: am I the same thread as master? */
    if (pthread_equal(my_id, master_id)) {
        printf("Thread %p: I am the Master thread!\n", (void *)my_id);
    } else {
        printf("Thread %p: I am just a worker.\n", (void *)my_id);
    }
    return NULL;
}

int main(void) {
    pthread_t worker_tid;

    /* Main thread records its own ID as "master" before creating others */
    master_id = pthread_self();

    pthread_create(&worker_tid, NULL, check_identity, NULL);
    check_identity(NULL);   /* Main thread also runs the check (will match master_id) */

    pthread_join(worker_tid, NULL);
    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Get your ID: pthread_t me = pthread_self();
 * 2. Compare two IDs: if (pthread_equal(id1, id2)) { ... }
 * 3. To identify "main" or "master": save it early - master_id = pthread_self();
 * 4. In any thread: if (pthread_equal(pthread_self(), master_id)) { I'm main }
 *
 * NOTE: pthread_t is opaque - don't assume it's an int. Use pthread_equal()
 * for comparison, never ==. For printing, cast to (void*) and use %p.
 */
