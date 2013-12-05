#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int msg1 = 1, msg2 = 2;
  int recv1 = 0, recv2 = 0;

  if (rank == 0) {
    MPI_Ssend(&msg1, 1, MPI_INT, 1, 10, MPI_COMM_WORLD);
    MPI_Rsend(&msg2, 1, MPI_INT, 1, 11, MPI_COMM_WORLD);
  } else if (rank == 1) {
    MPI_Request req;
    MPI_Irecv(&recv2, 1, MPI_INT, 0, 11, MPI_COMM_WORLD, &req);
    MPI_Recv(&recv1, 1, MPI_INT, 0, 10, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    MPI_Wait(&req, MPI_STATUS_IGNORE);
    printf("recv1=%d recv2=%d\n", recv1, recv2);
  }

  MPI_Finalize();
  return 0;
}