#include <omp.h>
#include <stdio.h>

int main(void) {
  const long n = 10000000;
  double sum = 0.0;

  #pragma omp parallel for reduction(+:sum)
  for (long i = 0; i < n; i++) {
    double x = (i + 0.5) / (double)n;
    sum += 4.0 / (1.0 + x * x);
  }

  double pi = sum / n;
  printf("pi ≈ %.12f\n", pi);
  return 0;
}