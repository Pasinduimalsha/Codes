#include <omp.h>
#include <stdio.h>

int main() {
  int nthreads, tid;

  /* Fork a team of threads with each thread having a private tid variable */
#pragma omp parallel private(tid)
  {

  /* Obtain and print thread id */
  tid = omp_get_thread_num();
  printf("Hello World from thread = %d\n", tid);

  /* Only master thread does this */
  if (tid == 0) 
    {
    nthreads = omp_get_num_threads();
    printf("Number of threads = %d\n", nthreads);
    }

  }  /* All threads join master thread and terminate */

  return 0;
}

/*
 * OUTPUT EXPLANATION
 * -----------------
 * When you run this program, you'll see output like:
 *
 *   Hello World from thread = 5
 *   Hello World from thread = 0
 *   Number of threads = 8
 *   Hello World from thread = 4
 *   Hello World from thread = 2
 *   ...
 *
 * Why the order looks random:
 * - All 8 threads run concurrently (in parallel)
 * - There's no synchronization before printf, so each thread prints
 *   whenever it reaches that line
 * - The OS/OpenMP runtime schedules threads, so the order varies each run
 *
 * Why "Number of threads" appears in the middle:
 * - Only thread 0 (master) executes the if (tid == 0) block
 * - Thread 0 prints that line while other threads print their own messages
 * - Output from different threads gets interleaved
 *
 * This interleaving is expected and shows that threads are truly running
 * in parallel. The output order will differ each time you run the program.
 */