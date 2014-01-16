#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

static double randr(unsigned int *seed) {
  return rand_r(seed) / (double)RAND_MAX;
}

int main(void) {
  const int outer = 2000;
  const int inner = 2000;
  double total = 0.0;

  double t1 = omp_get_wtime();

  #pragma omp parallel for reduction(+:total)
  for (int i = 0; i < outer; i++) {
    unsigned int seed = (unsigned int)omp_get_thread_num();
    for (int j = 0; j < inner; j++) {
      double x = randr(&seed);
      double y = randr(&seed);
      double z = randr(&seed);
      double u = randr(&seed);
      double v = randr(&seed);
      double w = randr(&seed);
      total += sin(x) + cos(y) + sqrt(z + 1.0) + x * y + u * v * w;
    }
  }

  double t2 = omp_get_wtime();
  printf("Total: %.3f\n", total);
  printf("Time : %.3f s\n", t2 - t1);
  return 0;
}