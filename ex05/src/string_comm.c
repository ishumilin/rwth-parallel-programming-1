#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void send_string(const char *str, int dest) {
  int len = (int)strlen(str) + 1; // include '\0'
  MPI_Send(&len, 1, MPI_INT, dest, 0, MPI_COMM_WORLD);
  MPI_Send(str, len, MPI_CHAR, dest, 1, MPI_COMM_WORLD);
}

static char *recv_string(int source) {
  int len = 0;
  MPI_Recv(&len, 1, MPI_INT, source, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
  char *buf = malloc((size_t)len);
  if (!buf) {
    return NULL;
  }
  MPI_Recv(buf, len, MPI_CHAR, source, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
  return buf;
}

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int rank, size, name_len;
  char processor_name[MPI_MAX_PROCESSOR_NAME];
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);
  MPI_Get_processor_name(processor_name, &name_len);

  if (rank == 0) {
    printf("Rank 0 on %s\n", processor_name);
    for (int i = 1; i < size; i++) {
      char *name = recv_string(i);
      if (name) {
        printf("Rank %d on %s\n", i, name);
        free(name);
      }
    }
  } else {
    send_string(processor_name, 0);
  }

  MPI_Finalize();
  return 0;
}