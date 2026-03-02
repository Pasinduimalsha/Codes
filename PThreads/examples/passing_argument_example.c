/*
 * PASSING ARGUMENT EXAMPLE
 * Shows how to safely pass a unique value to each thread using an array.
 */
#include <pthread.h>   /* pthread_create, pthread_exit */
#include <stdio.h>    /* printf */
#include <stdlib.h>   /* exit */

#define NUM_THREADS 5  /* Number of threads to create */

/* Thread function: receives one argument (we pass thread ID as void*) */
void *PrintHello(void *threadid)
{
   long tid;                    /* Local variable to hold our ID */
   tid = (long)threadid;        /* Cast void* back to long */
   printf("Hello World! It's me, thread #%ld!\n", tid);
   pthread_exit(NULL);         /* Thread exits (no return value needed) */
}

int main(int argc, char *argv[])
{
   pthread_t threads[NUM_THREADS];  /* Array of thread handles */
   long taskids[NUM_THREADS];       /* Array: one unique value per thread */
   int rc;                          /* Return code */
   long t;                           /* Loop variable */

   for (t = 0; t < NUM_THREADS; t++) {
      taskids[t] = t;   /* Store t in array - each slot has a STABLE value */
      printf("Creating thread %ld\n", t);
      /* Pass taskids[t] (the VALUE), NOT &t - avoids race condition! */
      rc = pthread_create(&threads[t], NULL, PrintHello, (void *)taskids[t]);
      if (rc) {
         printf("ERROR; return code from pthread_create() is %d\n", rc);
         exit(-1);
      }
   }

   /* Main exits - threads may still be running; they'll finish on their own */
   pthread_exit(NULL);
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Use an array: long ids[N]; for (i=0; i<N; i++) ids[i] = i;
 * 2. Pass the VALUE: pthread_create(..., (void*)ids[i]);  (NOT &i)
 * 3. In thread: long my_id = (long)arg;
 * 4. WHY array? If you pass &i, the loop variable changes before the thread
 *    reads it - you get wrong/duplicate IDs. The array gives each thread
 *    its own stable copy.
 */
