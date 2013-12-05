#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fill_buffer(double *buf, size_t n, double value) {
  for (size_t i = 0; i < n; i++) {
    buf[i] = value;
  }
}

int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);

  int world_rank, world_size;
  MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
  MPI_Comm_size(MPI_COMM_WORLD, &world_size);

  int dims[1] = {world_size};
  int periods[1] = {1};
  MPI_Comm cart_comm;
  MPI_Cart_create(MPI_COMM_WORLD, 1, dims, periods, 0, &cart_comm);

  int left, right;
  MPI_Cart_shift(cart_comm, 0, 1, &left, &right);

  const int iterations = 1000;
  const size_t n = 1000000;
  double *send_buf = malloc(n * sizeof(double));
  double *recv_buf = malloc(n * sizeof(double));
  if (!send_buf || !recv_buf) {
    perror("malloc");
    MPI_Abort(MPI_COMM_WORLD, 1);
  }

  fill_buffer(send_buf, n, (double)world_rank);

  // a) Sendrecv + memcpy loop
  double t1 = MPI_Wtime();
  for (int it = 0; it < iterations; it++) {
    MPI_Sendrecv(send_buf, (int)n, MPI_DOUBLE, right, 0,
                 recv_buf, (int)n, MPI_DOUBLE, left, 0,
                 cart_comm, MPI_STATUS_IGNORE);
    memcpy(send_buf, recv_buf, n * sizeof(double));
  }
  double t2 = MPI_Wtime();
  if (world_rank == 0) {
    printf("Sendrecv+memcpy: %.3f s\n", t2 - t1);
  }

  // b) Nonblocking split exchange
  size_t half = n / 2;
  t1 = MPI_Wtime();
  for (int it = 0; it < iterations; it++) {
    MPI_Request reqs[4];
    MPI_Irecv(recv_buf, (int)half, MPI_DOUBLE, left, 1, cart_comm, &reqs[0]);
    MPI_Irecv(recv_buf + half, (int)half, MPI_DOUBLE, right, 2, cart_comm,
              &reqs[1]);
    MPI_Isend(send_buf, (int)half, MPI_DOUBLE, left, 2, cart_comm, &reqs[2]);
    MPI_Isend(send_buf + half, (int)half, MPI_DOUBLE, right, 1, cart_comm,
              &reqs[3]);
    MPI_Waitall(4, reqs, MPI_STATUSES_IGNORE);
    memcpy(send_buf, recv_buf, n * sizeof(double));
  }
  t2 = MPI_Wtime();
  if (world_rank == 0) {
    printf("Nonblocking split: %.3f s\n", t2 - t1);
  }

  // c) Persistent communication
  MPI_Request preqs[4];
  MPI_Recv_init(recv_buf, (int)half, MPI_DOUBLE, left, 3, cart_comm, &preqs[0]);
  MPI_Recv_init(recv_buf + half, (int)half, MPI_DOUBLE, right, 4, cart_comm,
                &preqs[1]);
  MPI_Send_init(send_buf, (int)half, MPI_DOUBLE, left, 4, cart_comm, &preqs[2]);
  MPI_Send_init(send_buf + half, (int)half, MPI_DOUBLE, right, 3, cart_comm,
                &preqs[3]);

  t1 = MPI_Wtime();
  for (int it = 0; it < iterations; it++) {
    MPI_Startall(4, preqs);
    MPI_Waitall(4, preqs, MPI_STATUSES_IGNORE);
    memcpy(send_buf, recv_buf, n * sizeof(double));
  }
  t2 = MPI_Wtime();
  if (world_rank == 0) {
    printf("Persistent: %.3f s\n", t2 - t1);
  }

  for (int i = 0; i < 4; i++) {
    MPI_Request_free(&preqs[i]);
  }

  free(send_buf);
  free(recv_buf);
  MPI_Comm_free(&cart_comm);
  MPI_Finalize();
  return 0;
}