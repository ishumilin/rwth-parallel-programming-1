#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

static double do_some_computation(int i) {
  double t = 0.0;
  for (int j = 0; j < i * i; j++) {
    t += sin((double)j) * cos((double)j);
  }
  return t;
}

int main(int argc, char *argv[]) {
  const int dimension = 500;
  double result = 0.0;

  double t1 = omp_get_wtime();

  #pragma omp parallel for reduction(+:result) schedule(dynamic)
  for (int i = 0; i < dimension; i++) {
    result += do_some_computation(i);
  }

  double t2 = omp_get_wtime();
  printf("Computation took %.3lf seconds.\n", t2 - t1);
  printf("Result is %.3lf.\n", result);

  return 0;
}
