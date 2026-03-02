/*
 * pthread_detach(thread) - Detach a thread AFTER creation.
 * Unlike pthread_attr_setdetachstate (set at create time), pthread_detach
 * is called on an already-created joinable thread to make it detached.
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* background_task(void* arg) {
    printf("Thread: Running...\n");
    sleep(1);
    printf("Thread: Done. Will clean up itself (detached).\n");
    return NULL;
}

int main(void) {
    pthread_t tid;

    /* Create thread as JOINABLE (default) */
    pthread_create(&tid, NULL, background_task, NULL);

    /* Detach it - we no longer need to join; thread cleans up when done */
    pthread_detach(tid);

    printf("Main: Thread detached. No join needed.\n");
    sleep(2);  /* Wait for thread to finish before main exits */
    return 0;
}
