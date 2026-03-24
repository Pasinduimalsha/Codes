#include <stdio.h>
#include <stdlib.h>

#define DARTS 10000
#define ROUNDS 100
#define sqr(x) ((x) * (x))

void srandom(unsigned seed);
long random(void);
double dboard(int darts);

int main(int argc, char *argv[])
{
  double pi, avepi;
  int i;

  printf("Starting serial version of pi calculation using dartboard algorithm...\n");
  srandom(5);
  avepi = 0;
  for (i = 0; i < ROUNDS; i++)
  {
    pi = dboard(DARTS);
    avepi = ((avepi * i) + pi) / (i + 1);
    printf("   After %3d throws, average value of pi = %10.8f\n", (DARTS * (i + 1)), avepi);
  }
  printf("\nReal value of PI: 3.1415926535897 \n");

  return 0;
}

double dboard(int darts)
{
  double x_coord, y_coord, pi, r;
  int score, n;
  unsigned int cconst;

  if (sizeof(cconst) != 4)
  {
    printf("Wrong data size for cconst variable in dboard routine!\n");
    exit(1);
  }

  cconst = 2 << (31 - 1);
  score = 0;

  for (n = 1; n <= darts; n++)
  {
    r = (double)random() / cconst;
    x_coord = (2.0 * r) - 1.0;
    r = (double)random() / cconst;
    y_coord = (2.0 * r) - 1.0;

    if ((sqr(x_coord) + sqr(y_coord)) <= 1.0)
      score++;
  }

  pi = 4.0 * (double)score / (double)darts;
  return (pi);
}

