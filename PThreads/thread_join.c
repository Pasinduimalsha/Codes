/*
 * Example: pthread_create and pthread_join
 *
 * Two threads increment different halves of an array in parallel.
 * pthread_join ensures main waits for both threads before continuing.
 * After the joins, we are 100% sure the entire array is updated.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 1000000
#define HALF       (ARRAY_SIZE / 2)

typedef struct {
    int *array;
    int start;
    int count;
} block_t;

void *incer(void *arg) {
    block_t *b = (block_t *)arg;
    for (int i = 0; i < b->count; i++) {
        b->array[b->start + i]++;
    }
    return NULL;
}

int main(void) {
    int *array = calloc(ARRAY_SIZE, sizeof(int));
    if (!array) return 1;

    block_t sb1 = { array, 0,         HALF };   // First 500k
    block_t sb2 = { array, HALF,      HALF };   // Second 500k

    pthread_t th1, th2;

    // Start incrementing first 500k
    (void) pthread_create(&th1, NULL, incer, &sb1);
    // Start incrementing second 500k
    (void) pthread_create(&th2, NULL, incer, &sb2);

    // Wait for thread 1 to finish
    (void) pthread_join(th1, NULL);
    // Wait for thread 2 to finish
    (void) pthread_join(th2, NULL);

    // After these two lines, we are 100% sure the entire array is updated.
    printf("Array updated. Sample: array[0]=%d, array[%d]=%d\n",
           array[0], HALF, array[HALF]);

    free(array);
    return 0;
}
