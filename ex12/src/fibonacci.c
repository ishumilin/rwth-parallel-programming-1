#include <omp.h>
#include <stdio.h>

static int fib(int n) {
  if (n < 2) {
    return n;
  }
  int x, y;
  #pragma omp task shared(x)
  x = fib(n - 1);
  #pragma omp task shared(y)
  y = fib(n - 2);
  #pragma omp taskwait
  return x + y;
}

int main(void) {
  int n;
  printf("Please insert n, to calculate fib(n): \n");
  if (scanf("%d", &n) != 1) {
    return 1;
  }

  double start = omp_get_wtime();
  int result = 0;
  #pragma omp parallel
  {
    #pragma omp single
    result = fib(n);
  }
  double end = omp_get_wtime();

  printf("fib(%d)=%d\n", n, result);
  printf("calculation took %lf sec\n", end - start);
  return 0;
}