#include <mpi.h>
#include <stdbool.h>
#include <stdio.h>

static void Bcast_bool(void *buf, int count, MPI_Datatype dtype, bool root,
                       MPI_Comm comm) {
  int rank, size;
  MPI_Comm_rank(comm, &rank);
  MPI_Comm_size(comm, &size);

  int root_rank = root ? rank : -1;
  MPI_Allreduce(MPI_IN_PLACE, &root_rank, 1, MPI_INT, MPI_MAX, comm);

  MPI_Bcast(buf, count, dtype, root_rank, comm);
}

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int value = 0;
  bool is_root = (rank == 2); // pick rank 2 as root
  if (is_root) {
    value = 777;
  }

  Bcast_bool(&value, 1, MPI_INT, is_root, MPI_COMM_WORLD);
  printf("Rank %d got %d\n", rank, value);

  MPI_Finalize();
  return 0;
}