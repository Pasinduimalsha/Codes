#include <pthread.h>
#include <stdio.h>

void* background_task(void* arg) {
    printf("I am a background thread. I'll clean myself up!\n");
    return NULL;
}

int main() {
    pthread_t tid;
    pthread_attr_t attr;

    // 1. Initialize the attribute object
    pthread_attr_init(&attr);

    // 2. Set the state to DETACHED
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    // 3. Create the thread with these attributes
    pthread_create(&tid, &attr, background_task, NULL);

    // 4. Destroy the attr object (the thread is already running with the setting)
    pthread_attr_destroy(&attr);

    printf("Main: I don't need to join that thread. I'm moving on.\n");

    // We sleep just so the program doesn't end before the thread prints
    pthread_exit(NULL);
}
