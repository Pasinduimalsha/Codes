#include <pthread.h>
#include <stdio.h>

void* print_message(void* ptr) {
    printf("Hello from the new thread!\n");
    return NULL;
}

int main() {
    pthread_t thread_id;

    // Create the thread
    pthread_create(&thread_id, NULL, print_message, NULL);
    printf("Thread created with ID: %d\n", thread_id);

    // Wait for the thread to finish before closing the program
    pthread_join(thread_id, NULL);

    printf("Thread finished. Back in main.\n");
    return 0;
}

// Craete