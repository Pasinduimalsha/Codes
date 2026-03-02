/*
 * OpenMP Reduction Example
 * Computes sum of a[i]*b[i] in parallel. The reduction(+:sum) clause creates
 * a private copy of sum per thread, each thread computes partial sum, then
 * all partial sums are combined at the end.
 */
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
int   i, n;
float a[100], b[100], sum;

/* Some initializations */
n = 100;
for (i = 0; i < n; i++)
  a[i] = b[i] = i * 1.0;
sum = 0.0;

#pragma omp parallel for reduction(+:sum)
  for (i = 0; i < n; i++)
    sum = sum + (a[i] * b[i]);

printf("   Sum = %f\n", sum);

  return 0;
}

/*
 * REDUCTION CLAUSE - Key concepts
 * -------------------------------
 * 1. reduction(+:sum): Each thread gets a private copy of sum (init to 0).
 *    Each thread computes its own partial sum. At the end, all partial sums
 *    are combined with + and the result is stored in the original sum.
 *
 * 2. Without reduction: sum would be shared - race condition! Multiple threads
 *    would read-modify-write sum simultaneously, causing wrong results.
 *
 * 3. Formula: sum = sum of (a[i]*b[i]) for i=0..99
 *    Since a[i]=b[i]=i), sum = 0^2 + 1^2 + 2^2 + ... + 99^2
 *    = 99*100*199/6 = 328350
 */
