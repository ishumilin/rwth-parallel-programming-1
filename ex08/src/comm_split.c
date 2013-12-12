#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  int color = rank / 3;
  MPI_Comm sub_comm;
  MPI_Comm_split(MPI_COMM_WORLD, color, rank, &sub_comm);

  int value = rank;
  int result = 0;
  MPI_Op op = MPI_SUM;
  if (color == 1) op = MPI_PROD;
  if (color == 2) op = MPI_BOR;

  MPI_Reduce(&value, &result, 1, MPI_INT, op, 0, sub_comm);

  int sub_rank;
  MPI_Comm_rank(sub_comm, &sub_rank);
  int root_result = 0;
  if (sub_rank == 0) {
    root_result = result;
    printf("Group %d root rank %d result %d\n", color, rank, result);
  }

  int world_group_ranks[3] = {0, 3, 6};
  MPI_Group world_group, root_group;
  MPI_Comm_group(MPI_COMM_WORLD, &world_group);
  MPI_Group_incl(world_group, 3, world_group_ranks, &root_group);

  MPI_Comm root_comm;
  MPI_Comm_create_group(MPI_COMM_WORLD, root_group, 0, &root_comm);

  if (root_comm != MPI_COMM_NULL) {
    int root_rank;
    MPI_Comm_rank(root_comm, &root_rank);
    int final_result = 0;
    MPI_Reduce(&root_result, &final_result, 1, MPI_INT, MPI_BXOR, 0,
               root_comm);
    if (root_rank == 0) {
      printf("Final XOR of group results: %d\n", final_result);
    }
  }

  MPI_Group_free(&root_group);
  MPI_Group_free(&world_group);
  MPI_Comm_free(&sub_comm);
  if (root_comm != MPI_COMM_NULL) {
    MPI_Comm_free(&root_comm);
  }

  MPI_Finalize();
  return 0;
}