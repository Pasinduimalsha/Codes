#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void* worker_routine(void* arg) {
    while(1) {
        printf("Worker: I'm working...\n");
        sleep(1); // This is a "Cancellation Point"
    }
    return NULL;
}

int main() {
    pthread_t tid;
    pthread_create(&tid, NULL, worker_routine, NULL);

    sleep(3); // Let it work for 3 seconds

    printf("Main: Canceling the worker!\n");
    pthread_cancel(tid); // Send the request

    void* res;
    pthread_join(tid, &res); // Wait to see if it actually died

    if (res == PTHREAD_CANCELED)
        printf("Main: Worker was successfully canceled.\n");

    return 0;
}


//  Cancel