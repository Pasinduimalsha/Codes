
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define VECLEN 100

float a[VECLEN], b[VECLEN], sum;

void dotprod(void)
{
int i, tid;

tid = omp_get_thread_num();
#pragma omp for reduction(+:sum)
  for (i = 0; i < VECLEN; i++)
    {
    sum = sum + (a[i] * b[i]);
    printf("  tid= %d i=%d\n", tid, i);
    }
}

int main(int argc, char *argv[])
{
int i;

for (i = 0; i < VECLEN; i++)
  a[i] = b[i] = 1.0 * i;
sum = 0.0;

#pragma omp parallel
  dotprod();

printf("Sum = %f\n", sum);

  return 0;
}

/*
 * ORPHANED DIRECTIVE - Key concepts
 * ----------------------------------
 * 1. "Orphaned" = The #pragma omp for is inside dotprod(), NOT next to the
 *    #pragma omp parallel. The parallel region is in main; the work-sharing
 *    directive is in a called function. OpenMP allows this - the for directive
 *    binds to the enclosing parallel region (the one that created the threads).
 *
 * 2. Scoping: sum must be visible to all threads. As a global variable, it is
 *    shared. The reduction(+:sum) creates private copies during the loop, then
 *    combines them into the global sum at the end.
 *
 * 3. Dot product: sum = a[0]*b[0] + a[1]*b[1] + ... + a[99]*b[99]
 *    With a[i]=b[i]=i, sum = 0 + 1 + 4 + 9 + ... + 99^2 = 328350
 *
 * 4. Each thread calls dotprod() - but the omp for inside divides the loop
 *    iterations among them. Only one "team" of threads, one combined result.
 */
