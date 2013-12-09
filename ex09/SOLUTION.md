# Exercise 9 — Cache Coherence

## Task 1 — Short Answers
**a)** **AMAT** (average memory access time) is best for performance.
**b)** Cache coherence = ensuring all processors see a consistent value for shared data.
**c)** Snooping uses a shared bus with broadcast invalidations; directory uses centralized/distributed directories to track sharers.
**d)** Snooping: bus scalability bottleneck. Directory: higher storage/latency overhead.

---

## Task 2 — Bus Serialization + Cache States

### a) Serialized sequence
The bus executes concurrent accesses in processor ID order (CPU2 last). The serialized sequence is:

1. `CPU0 r0`
2. `CPU1 r0`
3. `CPU2 r1`
4. `CPU0 M0 = D`
5. `CPU1 M1 = B`
6. `CPU2 M0 = C`
7. `CPU0 r0`
8. `CPU1 r0`
9. `CPU2 M0 = A`
10. `CPU0 M0 = B`
11. `CPU1 M0 = C`

### b) Cache state summary
The final write to `M0` is by CPU1, so memory value is **C**. CPU1 has the only valid, exclusive copy of block 0.

### c) Processor with complete valid cache
**CPU1**.

---

## Task 3 — Two-CPU Cache Trace

I use a direct-mapped cache with 2 lines (block mod 2). Each block holds two values.

### a) State evolution (summary)
I tracked cache states step-by-step; final memory values:
- `a = 1`
- `b = 2`
- `c = 1`
- `d = 1`

### b) True vs false sharing
- True sharing: operations on the same variable (`a`, `b`, `c`, `d`).
- False sharing: accesses to different variables in the same cache block (e.g., `a` and `b`, or `c` and `d`).

Writes to `a`/`b` after the other CPU touched the same block are **false sharing** if different variable, **true** if same.