# Exercise 10 — OpenMP Basics

## Task 1 — What is OpenMP?
**OpenMP** is a shared-memory parallel programming API for C/C++/Fortran using compiler directives, runtime routines, and environment variables.

**Advantages:** easy incremental parallelization, portable, good for loops.
**Disadvantages:** shared-memory only, limited control, race conditions if misused.

## Task 2 — OpenMP API components
1. Compiler directives (`#pragma omp ...`)
2. Runtime library routines (`omp_get_num_threads`)
3. Environment variables (`OMP_NUM_THREADS`)

**b)** Conditional compilation: `#ifdef _OPENMP`

**c)** If compiler doesn’t support OpenMP, pragmas are ignored and code runs serially.

## Task 3 — Fork-Join Model
OpenMP starts in a single thread. At a parallel region, it forks threads; at the end, threads join back.

## Task 4 — Reduction, Sync, Memory Model
**a)** Reduction variable: a shared variable combined across threads (e.g., sum).
**b)** Sync methods: `barrier`, `critical`, `atomic`, `ordered`, `flush`.
**c)** Memory model: shared memory with explicit flushes to ensure consistency.