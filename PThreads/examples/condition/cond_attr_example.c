/*
 * pthread_condattr_init(attr)
 * pthread_condattr_destroy(attr)
 * pthread_cond_init(condition, attr)
 * pthread_cond_destroy(condition)
 *
 * Create condition variable with custom attributes object.
 */
#include <pthread.h>
#include <stdio.h>

int main(void) {
    pthread_cond_t cond;
    pthread_condattr_t attr;

    /* 1. Initialize the condition variable attributes object */
    if (pthread_condattr_init(&attr) != 0) {
        perror("pthread_condattr_init");
        return 1;
    }

    /* 2. Create condition variable using the attributes */
    if (pthread_cond_init(&cond, &attr) != 0) {
        perror("pthread_cond_init");
        pthread_condattr_destroy(&attr);
        return 1;
    }

    printf("Condition variable created with custom attributes.\n");

    /* 3. Destroy condition variable first */
    pthread_cond_destroy(&cond);

    /* 4. Destroy attributes object */
    if (pthread_condattr_destroy(&attr) != 0) {
        perror("pthread_condattr_destroy");
        return 1;
    }

    printf("Condition variable and attributes destroyed.\n");
    return 0;
}
