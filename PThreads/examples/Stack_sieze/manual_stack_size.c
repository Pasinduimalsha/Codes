/*
 * MANUAL STACK SIZE - Allocate stack memory yourself and assign it to the thread.
 * Use when you need full control over where the stack lives (e.g., in a specific
 * memory region, or to share/reuse stack memory in a custom way).
 */
#include <pthread.h>   /* pthread_create, pthread_join, pthread_attr_* */
#include <stdio.h>     /* printf, perror, fprintf */
#include <stdlib.h>    /* malloc, free */

#define STACK_SIZE (1024 * 1024)  /* 1 MB stack - size we will allocate ourselves */

void *my_task(void *arg) {
    printf("Thread running with manually allocated stack!\n");
    return NULL;
}

int main() {
    pthread_t tid;           /* Thread handle */
    pthread_attr_t attr;     /* Attributes object */
    void *my_stack;          /* Pointer to our malloc'd stack memory */
    size_t size = STACK_SIZE;/* Size in bytes */

    pthread_attr_init(&attr);  /* Initialize with defaults */

    /* Step 1: Allocate memory for the stack - we own this block */
    my_stack = malloc(size);
    if (!my_stack) {
        perror("malloc");
        return 1;
    }

    /* Step 2: Tell the thread to use THIS block as its stack.
     * pthread_attr_setstack(attr, addr, size) sets both address and size.
     * The thread will use [addr, addr+size) for its stack. */
    if (pthread_attr_setstack(&attr, my_stack, size) != 0) {
        fprintf(stderr, "pthread_attr_setstack failed (may not be supported on this system)\n");
        free(my_stack);
        pthread_attr_destroy(&attr);
        return 1;
    }

    pthread_create(&tid, &attr, my_task, NULL);  /* Create thread with our stack */
    pthread_join(tid, NULL);                       /* Wait for it to finish */

    pthread_attr_destroy(&attr);
    free(my_stack);  /* We allocated it, so we must free it */
    printf("Main: done.\n");
    return 0;
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. malloc(size) - allocate the stack block yourself
 * 2. pthread_attr_init(&attr)
 * 3. pthread_attr_setstack(&attr, my_stack, size) - assign your block to the thread
 * 4. pthread_create(&tid, &attr, func, NULL) - create thread with this attr
 * 5. pthread_join(tid, NULL)
 * 6. free(my_stack) - you allocated it, you free it (after join!)
 * 7. pthread_attr_destroy(&attr)
 *
 * NOTE: Only free my_stack AFTER the thread has exited (join). The thread
 * uses that memory while running. Also, pthread_attr_setstack may not be
 * supported on all systems (e.g. some macOS versions).
 */
