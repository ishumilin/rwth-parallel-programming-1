# Exercise 11 — OpenMP Practice

## Task 1 — Parallel Loop Directives
Add `#pragma omp parallel for private(y) shared(A,D,x)` and update `y` reduction if needed.

**Static vs Dynamic scheduling:** static assigns chunks upfront; dynamic assigns chunks at runtime (better for imbalance).

## Task 2 — π Approximation
Source: `src/pi.c`

Run:
```bash
gcc -fopenmp src/pi.c -o output/pi
OMP_NUM_THREADS=2 ./output/pi
```

## Task 3 — mc.c Parallelization
Source: `src/mc.c`

Run:
```bash
gcc -fopenmp src/mc.c -o output/mc
OMP_NUM_THREADS=4 ./output/mc
```