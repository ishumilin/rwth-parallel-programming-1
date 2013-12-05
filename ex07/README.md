# Exercise 7 — MPI Neighbor Exchange + Semantics

## Task 1 — 1D Torus Exchange
Source: `src/neighbor_exchange.c`

Includes:
- `MPI_Cart_create` + `MPI_Cart_shift`
- Sendrecv exchange + memcpy for 1000 iterations
- Nonblocking split exchange
- Persistent communication variant

Run:
```bash
mpicc src/neighbor_exchange.c -o output/neighbor_exchange
mpirun -np 4 output/neighbor_exchange
```

## Task 2 — Send/Recv modes
**Synchronous send** waits for matching receive handshake.
**Ready send** assumes matching receive already posted; otherwise error/undefined.
**Blocking recv** waits for completion; **nonblocking recv** returns immediately and completes later.

Source: `src/send_modes.c`

## Task 3 — Erroneous MPI program
Source: `src/erroneous_fixed.c`

Fixes:
1. `MPI_Comm_rank` should use `MPI_COMM_WORLD`
2. `MPI_Comm_size` missing
3. Non-root ranks never receive broadcast
4. Wrong datatype in `MPI_Send` (should be `MPI_DOUBLE`)
5. `MPI_Send` should run on non-root branch (root already receives)

## Task 4 — Boolean-root Broadcast
Source: `src/bcast_bool.c`

Strategy: reduce the boolean root to find integer root, then call `MPI_Bcast`.