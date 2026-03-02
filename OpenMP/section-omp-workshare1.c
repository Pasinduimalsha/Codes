#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define N     50

int main(int argc, char *argv[])
{
int i, nthreads, tid;
float a[N], b[N], c[N], d[N];

/* Some initializations */
for (i = 0; i < N; i++) {
  a[i] = i * 1.5;
  b[i] = i + 22.35;
  c[i] = d[i] = 0.0;
}

#pragma omp parallel shared(a,b,c,d,nthreads) private(i,tid)
  {
  tid = omp_get_thread_num();
  if (tid == 0)
    {
    nthreads = omp_get_num_threads();
    printf("Number of threads = %d\n", nthreads);
    }
  printf("Thread %d starting...\n", tid);

  #pragma omp sections nowait
    {
    #pragma omp section
      {
      printf("Thread %d doing section 1\n", tid);
      for (i = 0; i < N; i++)
        {
        c[i] = a[i] + b[i];
        printf("Thread %d: c[%d]= %f\n", tid, i, c[i]);
        }
      }

    #pragma omp section
      {
      printf("Thread %d doing section 2\n", tid);
      for (i = 0; i < N; i++)
        {
        d[i] = a[i] * b[i];
        printf("Thread %d: d[%d]= %f\n", tid, i, d[i]);
        }
      }

    }  /* end of sections */

    printf("Thread %d done.\n", tid);

  }  /* end of parallel section */

  return 0;
}

/*
 * SECTIONS WORK-SHARING - Key concepts
 * -------------------------------------
 * 1. #pragma omp sections: Each section is assigned to ONE thread.
 *    Section 1 (c[i]=a[i]+b[i]) runs on one thread, Section 2 (d[i]=a[i]*b[i])
 *    runs on another. Different work, different threads - not loop splitting.
 *
 * 2. #pragma omp section: Marks a block of code as one "job" for a thread.
 *
 * 3. nowait: Threads don't wait at the end of sections - they continue
 *    immediately to "Thread %d done." Without nowait, there's an implicit
 *    barrier and all threads wait for all sections to finish.
 *
 * 4. With 2+ threads: Thread 0 might do section 1, Thread 1 does section 2.
 *    With 1 thread: The single thread does both sections sequentially.
 *
 * 5. c[i] = a[i] + b[i] = i*1.5 + (i+22.35)
 *    d[i] = a[i] * b[i] = (i*1.5) * (i+22.35)
 */
