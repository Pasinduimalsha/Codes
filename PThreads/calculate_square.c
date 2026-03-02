#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void* calculate_square(void* arg) {
    int val = *(int*)arg;

    // We must allocate memory on the HEAP, not the stack!
    int* result = malloc(sizeof(int));
    *result = val * val;

    printf("Thread: Calculation finished. Exiting...\n");

    // Explicitly exit and pass the pointer to the result
    pthread_exit((void*)result);
}

int main() {
    pthread_t thread_id;
    int input = 5;
    void* exit_status;

    pthread_create(&thread_id, NULL, calculate_square, &input);

    // Join catches the 'exit_status' passed by pthread_exit
    pthread_join(thread_id, &exit_status);

    printf("Main: Thread sent back the value: %d\n", *(int*)exit_status);

    free(exit_status); // Clean up the heap memory
    return 0;
}


// Exit