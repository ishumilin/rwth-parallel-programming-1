# Exercise 6 — Broadcast + MPI Terms + Timing

## Task 1 — Custom Broadcasts
Source: `src/bcast.c`

- `Bcast_simple`: root sends in a loop
- `get_parent`, `get_left_child`, `get_right_child`
- `Bcast_tree`: binary-tree broadcast

Run:
```bash
mpicc src/bcast.c -o output/bcast
mpirun -np 8 output/bcast
```

## Task 2 — MPI Terms
**a)** Rank
**b)** Tag
**c)** Reduction operations / predefined operations
**d)** `MPI_COMM_WORLD`, `MPI_COMM_SELF`

## Task 3 — MPI_Bcast timing
Source: `src/bcast_timing.c`

Run:
```bash
mpicc src/bcast_timing.c -o output/bcast_timing
mpirun -np 16 output/bcast_timing
```

Observations: root typically measures higher timing due to initiating communication; tree topology leads to variance.

> **Note on Output Variance:**
> Timing can vary due to scheduling and network effects when multiple processes share resources.
