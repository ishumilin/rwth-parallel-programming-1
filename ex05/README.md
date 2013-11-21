# Exercise 5 — MPI Basics

## Task 1 — Hello World
Source: `src/hello_mpi.c`

Run (8 processes):
```bash
mpicc src/hello_mpi.c -o output/hello_mpi
mpirun -np 8 output/hello_mpi
```

**Why rank order not deterministic?**
Because MPI processes run independently, and stdout is not synchronized. Scheduling and buffering differ.

## Task 2 — MPI_Sendrecv Interface + Semantics

**C interface (MPI standard):**
```c
int MPI_Sendrecv(const void *sendbuf, int sendcount, MPI_Datatype sendtype,
                 int dest, int sendtag,
                 void *recvbuf, int recvcount, MPI_Datatype recvtype,
                 int source, int recvtag,
                 MPI_Comm comm, MPI_Status *status);
```

**Semantics:** Performs a blocking send and a blocking receive in one call. It avoids deadlocks by internally coordinating the operations. `sendbuf` and `recvbuf` may overlap only in special cases. `dest/source` can be `MPI_PROC_NULL`. `status` returns information about the receive.

## Task 3 — Dynamic String Communication

Source: `src/string_comm.c`

- `send_string`: send length (int), then data
- `recv_string`: receive length, allocate, receive data
- Test: each process sends its processor name to rank 0

Run:
```bash
mpicc src/string_comm.c -o output/string_comm
mpirun -np 4 output/string_comm
```