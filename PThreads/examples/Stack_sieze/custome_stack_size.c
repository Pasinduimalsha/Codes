/*
 * CUSTOM STACK SIZE - Request a larger stack for threads that need lots of
 * local variables. The default stack (often 512 KB - 8 MB) may be too small.
 */
#include <pthread.h>   /* pthread_create, pthread_join, pthread_attr_* */
#include <stdio.h>     /* printf, fprintf */
#include <stdlib.h>    /* exit */

#define N 5000000  /* 5 million integers = ~20 MB on stack */

void *my_task(void *arg) {
    /* This local array lives on the STACK.
     * 5M ints × 4 bytes = 20 MB. Default stack is often 8 MB or less - overflow! */
    int large_array[N];
    large_array[0] = 42;
    printf("Thread successfully allocated stack memory! large_array[0] = %d\n",
           large_array[0]);
    return NULL;
}

int main() {
    pthread_t thread;       /* Thread handle */
    pthread_attr_t attr;    /* Attributes object */
    size_t stacksize;       /* Size in bytes */
    int rc;                 /* Return code */

    pthread_attr_init(&attr);  /* Initialize with defaults */

    /* Step 1: Get the default stack size first (optional - just to see it) */
    pthread_attr_getstacksize(&attr, &stacksize);
    printf("Default stack size: %zu bytes (%.1f MB)\n",
           stacksize, stacksize / (1024.0 * 1024.0));

    /* Step 2: Set a larger size (32 MB) so large_array[N] fits */
    stacksize = 32 * 1024 * 1024;
    rc = pthread_attr_setstacksize(&attr, stacksize);
    if (rc != 0) {
        fprintf(stderr, "pthread_attr_setstacksize failed: %d\n", rc);
        pthread_attr_destroy(&attr);
        return 1;
    }

    pthread_create(&thread, &attr, my_task, NULL);  /* Create with custom stack size */
    pthread_join(thread, NULL);

    pthread_attr_destroy(&attr);
    printf("Main: done.\n");
    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. pthread_attr_init(&attr)
 * 2. pthread_attr_setstacksize(&attr, size_in_bytes) - e.g. 32*1024*1024 for 32 MB
 * 3. pthread_create(&tid, &attr, func, NULL) - pass attr to create
 * 4. pthread_join(tid, NULL)
 * 5. pthread_attr_destroy(&attr)
 *
 * NOTE: Use pthread_attr_setstacksize when your thread has large local
 * variables (big arrays, deep recursion). The system allocates the stack
 * for you - you don't malloc/free. Default is often 512 KB - 8 MB depending
 * on platform. Check with pthread_attr_getstacksize if curious.
 */
