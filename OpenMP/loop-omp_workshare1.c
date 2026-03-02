#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define CHUNKSIZE   10
#define N       100

int main (int argc, char *argv[])
{
int nthreads, tid, i, chunk;
float a[N], b[N], c[N];

/* Some initializations */
for (i=0; i < N; i++)
  a[i] = b[i] = i * 1.0;
chunk = CHUNKSIZE;

#pragma omp parallel shared(a,b,c,nthreads,chunk) private(i,tid)
  {
  tid = omp_get_thread_num();
  if (tid == 0)
    {
    nthreads = omp_get_num_threads();
    printf("Number of threads = %d\n", nthreads);
    }
  printf("Thread %d starting...\n",tid);

  #pragma omp for schedule(dynamic,chunk)
  for (i=0; i<N; i++)
    {
    c[i] = a[i] + b[i];
    printf("Thread %d: c[%d]= %f\n",tid,i,c[i]);
    }

  }  /* end of parallel section */

  return 0;
}

/*
 * OUTPUT EXPLANATION
 * -----------------
 * This example demonstrates OpenMP loop work-sharing with DYNAMIC scheduling.
 *
 * Key concepts:
 *
 * 1. WORK-SHARING (#pragma omp for):
 *    - The loop iterations (i=0 to N-1) are divided among the team of threads
 *    - Each iteration c[i] = a[i] + b[i] is computed by exactly one thread
 *    - Without work-sharing, all threads would execute all iterations
 *
 * 2. DYNAMIC SCHEDULING (schedule(dynamic, chunk)):
 *    - Iterations are assigned to threads at runtime, not upfront
 *    - Each thread grabs a CHUNK (10) of iterations, completes them, then
 *      requests the next chunk until all 100 iterations are done
 *    - Good when iterations have varying workload - faster threads get more work
 *    - Contrast with STATIC: all work divided before execution begins
 *
 * 3. SHARED vs PRIVATE variables:
 *    - shared(a,b,c,nthreads,chunk): All threads read/write same arrays
 *    - private(i,tid): Each thread has its own copy - required for loop index
 *
 * 4. Output characteristics:
 *    - "Thread X: c[i]= value" shows which thread computed each c[i]
 *    - With dynamic scheduling, thread assignments vary run-to-run
 *    - c[i] = a[i] + b[i] = 2*i (since a[i]=b[i]=i), so c[0]=0, c[1]=2, etc.
 *
 * To compile (macOS with libomp):
 *   clang -Xclang -fopenmp -L$(brew --prefix libomp)/lib -I$(brew --prefix libomp)/include -lomp omp_workshare1.c -o omp_workshare1
 */




#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define CHUNKSIZE   10
#define N       100


int main() {
  int nthreads, tid, i, chunk;
  float a[N], b[N], c[N];

  for(i = 0; i < N: i++)
    a[i] = b[i] = i * 1.0;
  chunk = CHUNKSIZE;

  #pragma omp parallel shared(a,b,c, nthreads, chunk) private(i,tid)
  {
    tid = omp_get_thread_num();
    if(tid == 0){
      nthreads = omp_get_num_threads();
      printf("Number of threads = %d\n", nthreads);
    }
    printf("Thread %d starting...\n",tid);

    #pragma omp for schedule(dynamic,chunk)
    for(i = 0; i < N; i++){
      c[i] = a[i] + b[i];
      printf("Thread %d: c[%d]= %f\n",tid,i,c[i]);
    }
  }
  return 0;
}