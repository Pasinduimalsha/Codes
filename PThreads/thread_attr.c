/*
 * Example: pthread_attr_init() and pthread_attr_destroy()
 *
 * pthread_attr_init()  - Initialize thread attributes object with defaults
 * pthread_attr_destroy() - Destroy the attributes object when done
 *
 * The attributes object defines properties of threads created with pthread_create().
 * A single attributes object can be used for multiple pthread_create() calls.
 */

#include <pthread.h>
#include <stdio.h>

void* thread_func(void* arg) {
    printf("Thread running with custom attributes\n");
    return NULL;
}

int main() {
    pthread_t tid;
    pthread_attr_t attr;

    // Initialize the thread attributes object with default values
    if (pthread_attr_init(&attr) != 0) {
        perror("pthread_attr_init failed");
        return 1;
    }

    // (Optional) Modify attributes here, e.g.:
    // pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    // pthread_attr_setstacksize(&attr, 1024*1024);

    // Create thread using the attributes object
    if (pthread_create(&tid, &attr, thread_func, NULL) != 0) {
        perror("pthread_create failed");
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Destroy the attributes object - no longer needed after pthread_create
    if (pthread_attr_destroy(&attr) != 0) {
        perror("pthread_attr_destroy failed");
    }

    pthread_join(tid, NULL);
    printf("Main: Thread finished.\n");

    return 0;
}

/*
 * PTHREAD_ATTR_INIT / PTHREAD_ATTR_DESTROY - POSIX Summary
 * -------------------------------------------------------
 *
 * pthread_attr_init(pthread_attr_t *attr)
 *   - Initializes attr with default values for all attributes
 *   - Must be called before using attr with pthread_create()
 *   - Returns 0 on success, error number on failure (e.g. ENOMEM)
 *
 * pthread_attr_destroy(pthread_attr_t *attr)
 *   - Destroys the attributes object, frees any resources
 *   - attr may be set to invalid value; do not use after destroy
 *   - Can reinitialize with pthread_attr_init() if needed
 *   - Returns 0 on success
 *
 * Usage pattern:
 *   1. pthread_attr_init(&attr)
 *   2. Optionally set attributes (stack size, detach state, etc.)
 *   3. pthread_create(&tid, &attr, func, arg)
 *   4. pthread_attr_destroy(&attr)  -- safe to call after create
 *   5. pthread_join(tid, NULL)
 */
