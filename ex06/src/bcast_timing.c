#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  const int count = 10000;
  double *buffer = malloc((size_t)count * sizeof(double));
  if (!buffer) {
    perror("malloc");
    MPI_Abort(MPI_COMM_WORLD, 1);
  }

  for (int i = 0; i < count; i++) {
    buffer[i] = (double)i;
  }

  MPI_Barrier(MPI_COMM_WORLD);
  double t1 = MPI_Wtime();
  MPI_Bcast(buffer, count, MPI_DOUBLE, 0, MPI_COMM_WORLD);
  double t2 = MPI_Wtime();

  double elapsed = (t2 - t1) * 1e6; // microseconds
  printf("Rank %d timing: %.2f us\n", rank, elapsed);

  double min_t = 0.0, max_t = 0.0, sum_t = 0.0;
  MPI_Reduce(&elapsed, &min_t, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
  MPI_Reduce(&elapsed, &max_t, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
  MPI_Reduce(&elapsed, &sum_t, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

  if (rank == 0) {
    printf("Min: %.2f us\n", min_t);
    printf("Max: %.2f us\n", max_t);
    printf("Avg: %.2f us\n", sum_t / size);
  }

  free(buffer);
  MPI_Finalize();
  return 0;
}