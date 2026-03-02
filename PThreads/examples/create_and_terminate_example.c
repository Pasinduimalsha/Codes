/*
 * CREATE AND TERMINATE EXAMPLE
 * Creates a thread, lets it run, then cancels (terminates) it from main.
 */
#include <pthread.h>   /* pthread_create, pthread_join, pthread_cancel */
#include <stdio.h>     /* printf */
#include <unistd.h>    /* sleep */

/* Worker thread: runs in a loop until canceled */
void *worker_routine(void *arg) {
    while (1) {                              /* Infinite loop */
        printf("Worker: I'm working...\n");
        sleep(1);   /* Cancellation point - thread can be killed here */
    }
    return NULL;
}

int main() {
    pthread_t tid;    /* Thread handle */
    void *res;        /* Will receive PTHREAD_CANCELED if thread was canceled */

    /* Step 1: Create the thread - it starts running immediately */
    pthread_create(&tid, NULL, worker_routine, NULL);

    sleep(3);   /* Let the worker run for 3 seconds */

    /* Step 2: Request cancellation - send "please die" to the thread */
    printf("Main: Canceling the worker!\n");
    pthread_cancel(tid);

    /* Step 3: Wait for the thread to actually finish (join) */
    pthread_join(tid, &res);

    /* Step 4: Check if it was canceled (vs normal exit) */
    if (res == PTHREAD_CANCELED)
        printf("Main: Worker was successfully canceled.\n");

    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Create: pthread_create(&tid, NULL, my_func, NULL);
 * 2. Let it run: sleep(n); or do other work
 * 3. Cancel: pthread_cancel(tid);
 * 4. Join: pthread_join(tid, &res);  (must join even after cancel!)
 * 5. Check: if (res == PTHREAD_CANCELED) { ... }
 * 6. NOTE: Thread must hit a "cancellation point" (sleep, read, write, etc.)
 *    to actually die. A tight loop with no such calls may never cancel.
 */
