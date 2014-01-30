# Exercise 13 — OpenMP Advanced + Hybrid MPI/OpenMP

## Task 1 — Master vs Single
**a)** `master`: executed by master thread (rank 0) only, no implicit barrier. `single`: executed by only *one* thread (any thread), has implicit barrier unless `nowait`.

**b)** `single`: one thread executes, others wait. `critical`: all threads execute, but one at a time (mutual exclusion).

**c)** Problem: `omp_get_thread_num()` is not constant inside the parallel region. BUT the main issue is mixing `single` with conditional logic on `omp_get_thread_num()`. If thread != 0 hits `single`, it might be the one executing it. If thread 0 hits `master`, it prints "World". But if thread 0 arrives late, another thread might have already printed "Hello" (from single). The real issue: `single` implies a barrier. If some threads don't enter `single` (e.g. thread 0 due to if-condition), deadlock can occur.

**d)** Fix: remove the manual `omp_get_thread_num` checks or use `sections`.
Correct simple way:
```c
#pragma omp parallel
{
    #pragma omp single
    printf("Hello ");
    // Implicit barrier here ensures Hello is printed first? No, single doesn't sync with master.
    // Better:
    #pragma omp master
    printf("World\n");
}
```
Actually, better is just:
```c
#pragma omp parallel sections
{
    #pragma omp section
    printf("Hello ");
    #pragma omp section
    printf("World\n");
}
```
Or simply use `single` for "Hello" and `master` for "World" but ensure no deadlock.

## Task 2 — Orphaned Constructs
**a)** Orphaned construct: an OpenMP directive inside a function called from a parallel region, but not lexically enclosed in the parallel construct. It binds to the active parallel region dynamically.

**b)** Parallelize `for.c`: add `#pragma omp parallel for reduction(+:result) schedule(dynamic)`.
See `src/for_parallel.c`.

## Task 3 — Hybrid Hello World
Program: `src/hello_hybrid.c`.
Uses `MPI_Init_thread` with `MPI_THREAD_FUNNELED` or `SERIALIZED`.
Run with 2 processes × 4 threads.
