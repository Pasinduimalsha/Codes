/*
 * JOIN BUSY EXAMPLE
 * Creates multiple threads that do CPU work, then main waits for each via pthread_join.
 */
#include <pthread.h>   /* pthread_create, pthread_join, pthread_exit, pthread_attr_* */
#include <stdio.h>    /* printf */
#include <stdlib.h>   /* exit */
#include <math.h>     /* sin, tan */

#define NUM_THREADS 4  /* How many worker threads to create */

/* Thread function: must return void* and take void* argument */
void *BusyWork(void *t)
{
   int i;              /* Loop counter */
   long tid;           /* Thread ID (cast from void*) */
   double result = 0.0;/* Accumulator for fake CPU work */
   tid = (long)t;      /* Cast the void* argument back to long (our thread ID) */
   printf("Thread %ld starting...\n", tid);
   for (i = 0; i < 1000000; i++)   /* Do 1 million iterations of fake work */
   {
      result = result + sin(i) * tan(i);  /* CPU-intensive math */
   }
   printf("Thread %ld done. Result = %e\n", tid, result);
   pthread_exit((void *)t);  /* Exit and pass back our ID as the "return value" */
}

int main(int argc, char *argv[])
{
   pthread_t thread[NUM_THREADS];  /* Array of thread handles */
   pthread_attr_t attr;            /* Attributes object for thread creation */
   int rc;                         /* Return code from pthread calls */
   long t;                         /* Loop variable */
   void *status;                   /* Will receive the value from pthread_exit */

   /* Step 1: Initialize attributes and set thread as JOINABLE (default, but explicit) */
   pthread_attr_init(&attr);       /* Get default attributes */
   pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);  /* We will join these threads */

   /* Step 2: Create all threads */
   for (t = 0; t < NUM_THREADS; t++) {
      printf("Main: creating thread %ld\n", t);
      rc = pthread_create(&thread[t], &attr, BusyWork, (void *)t);  /* Pass t as argument */
      if (rc) {
         printf("ERROR; return code from pthread_create() is %d\n", rc);
         exit(-1);
      }
   }

   /* Step 3: Free the attributes (no longer needed) */
   pthread_attr_destroy(&attr);

   /* Step 4: Wait for each thread and get its exit status */
   for (t = 0; t < NUM_THREADS; t++) {
      rc = pthread_join(thread[t], &status);  /* Block until thread[t] finishes */
      if (rc) {
         printf("ERROR; return code from pthread_join() is %d\n", rc);
         exit(-1);
      }
      printf("Main: completed join with thread %ld having a status of %ld\n",
             t, (long)status);  /* status is what the thread passed to pthread_exit */
   }

   printf("Main: program completed. Exiting.\n");
   pthread_exit(NULL);  /* Exit main thread (waits for all threads if any are still running) */
}

/*
 * HOW TO IMPLEMENT THIS SIMPLY
 * ----------------------------
 * 1. Define your thread function: void* my_func(void* arg) { ... pthread_exit(value); }
 * 2. Create threads in a loop: pthread_create(&thread[i], NULL, my_func, (void*)i);
 * 3. Join them in a loop: pthread_join(thread[i], &status);
 * 4. Use PTHREAD_CREATE_JOINABLE if you need to wait and get results.
 * 5. The thread passes data back via pthread_exit(ptr); main gets it in status.
 */
