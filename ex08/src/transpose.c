#include <mpi.h>
#include <stdio.h>

static void print_matrix(const char *label, int m[5][5]) {
  printf("%s\n", label);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%3d ", m[i][j]);
    }
    printf("\n");
  }
}

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int mat[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      mat[i][j] = rank * 100 + i * 10 + j;
    }
  }

  MPI_Datatype col_type, resized_col;
  MPI_Type_vector(5, 1, 5, MPI_INT, &col_type);
  MPI_Type_create_resized(col_type, 0, sizeof(int), &resized_col);
  MPI_Type_commit(&resized_col);

  if (rank == 0) {
    MPI_Send(mat, 5, resized_col, 1, 0, MPI_COMM_WORLD);
    MPI_Recv(mat, 25, MPI_INT, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
  } else if (rank == 1) {
    int recv[5][5];
    MPI_Recv(recv, 25, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    MPI_Send(recv, 5, resized_col, 0, 1, MPI_COMM_WORLD);
  }

  if (rank == 0) {
    print_matrix("Transposed from rank 1:", mat);
  }

  MPI_Type_free(&resized_col);
  MPI_Type_free(&col_type);
  MPI_Finalize();
  return 0;
}