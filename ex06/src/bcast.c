#include <mpi.h>
#include <stdio.h>

static void Bcast_simple(void *buffer, int count, MPI_Datatype datatype,
                         MPI_Comm comm) {
  int rank, size;
  MPI_Comm_rank(comm, &rank);
  MPI_Comm_size(comm, &size);

  if (rank == 0) {
    for (int i = 1; i < size; i++) {
      MPI_Send(buffer, count, datatype, i, 0, comm);
    }
  } else {
    MPI_Recv(buffer, count, datatype, 0, 0, comm, MPI_STATUS_IGNORE);
  }
}

static int get_parent(int child, int num_nodes) {
  if (child <= 0 || child >= num_nodes) {
    return -1;
  }
  return (child - 1) / 2;
}

static int get_left_child(int parent, int num_nodes) {
  int child = 2 * parent + 1;
  return (child < num_nodes) ? child : -1;
}

static int get_right_child(int parent, int num_nodes) {
  int child = 2 * parent + 2;
  return (child < num_nodes) ? child : -1;
}

static void Bcast_tree(void *buffer, int count, MPI_Datatype datatype,
                       MPI_Comm comm) {
  int rank, size;
  MPI_Comm_rank(comm, &rank);
  MPI_Comm_size(comm, &size);

  int parent = get_parent(rank, size);
  if (parent != -1) {
    MPI_Recv(buffer, count, datatype, parent, 0, comm, MPI_STATUS_IGNORE);
  }

  int left = get_left_child(rank, size);
  int right = get_right_child(rank, size);

  if (left != -1) {
    MPI_Send(buffer, count, datatype, left, 0, comm);
  }
  if (right != -1) {
    MPI_Send(buffer, count, datatype, right, 0, comm);
  }
}

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int value = 0;
  if (rank == 0) {
    value = 42;
  }

  Bcast_simple(&value, 1, MPI_INT, MPI_COMM_WORLD);
  printf("[simple] Rank %d has value %d\n", rank, value);

  value = 0;
  if (rank == 0) {
    value = 99;
  }
  Bcast_tree(&value, 1, MPI_INT, MPI_COMM_WORLD);
  printf("[tree]   Rank %d has value %d\n", rank, value);

  MPI_Finalize();
  return 0;
}