# Exercise 8 — MPI Datatypes + Errors + Communicators

## Task 1 — Datatype Concepts
**a)** Type signature describes the sequence of basic types, independent of displacement; type map includes displacements.
**b)** Size = sum of basic type sizes; extent = span between lowest and highest byte incl. padding.
**c)** Sender/receiver may use different datatypes if type signatures match.
**d)** Derived datatypes must be committed; basic types need no commit.

## Task 2 — 5×5 Transpose During Transfer
Source: `src/transpose.c`

Two processes exchange a 5×5 matrix using `MPI_Type_vector` and `MPI_Type_create_resized`.

## Task 3 — Fix MPI Errors
Source: `src/erroneous_fixed.c`

Fixes:
1. `MPI_Comm_size` on `MPI_COMM_SELF` → should be `MPI_COMM_WORLD`
2. Missing `MPI_Comm_rank`
3. Non-root ranks never call `MPI_Bcast`
4. Tag mismatch in `MPI_Recv`
5. Missing `MPI_Finalize`

## Task 4 — Communicator Split + Group Reduce
Source: `src/comm_split.c`

Creates 3 groups with `MPI_Comm_split` and a 4th group from roots using `MPI_Group_incl`.