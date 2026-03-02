/*
 * pthread_cond_init(condition, attr)
 * pthread_cond_destroy(condition)
 *
 * Create and destroy a condition variable. Use attr=NULL for default attributes.
 */
#include <pthread.h>
#include <stdio.h>

int main(void) {
    pthread_cond_t cond;

    /* Initialize with default attributes (NULL) */
    if (pthread_cond_init(&cond, NULL) != 0) {
        perror("pthread_cond_init");
        return 1;
    }

    printf("Condition variable created successfully.\n");

    /* Destroy when done */
    if (pthread_cond_destroy(&cond) != 0) {
        perror("pthread_cond_destroy");
        return 1;
    }

    printf("Condition variable destroyed.\n");
    return 0;
}
