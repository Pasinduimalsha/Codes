/*
 * Example 1 - Thread Argument Passing
 *
 * Demonstrates how to pass a simple integer to each thread.
 * The calling thread uses a unique data structure (taskids array) for each
 * thread, ensuring that each thread's argument remains intact throughout
 * the program. (Avoids race conditions from passing &loop_variable.)
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define NUM_THREADS     5

void *PrintHello(void *threadid)
{
   long tid;
   tid = (long)threadid;
   printf("Hello World! It's me, thread #%ld!\n", tid);
   pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
   pthread_t threads[NUM_THREADS];
   long taskids[NUM_THREADS];
   int rc;
   long t;

   for (t = 0; t < NUM_THREADS; t++) {
      taskids[t] = t;
      printf("Creating thread %ld\n", t);
      rc = pthread_create(&threads[t], NULL, PrintHello, (void *)taskids[t]);
      if (rc) {
         printf("ERROR; return code from pthread_create() is %d\n", rc);
         exit(-1);
      }
   }

   pthread_exit(NULL);
}

// Argument Passing