# Exercise 4 — Processes, Networks, CPU Time

## Task 1 — Threads vs Processes
- **Processes**: separate address spaces, heavier context switch, communicate via IPC.
- **Threads**: share address space, cheaper to create/switch, but require synchronization to avoid races.

---

## Task 2 — 4×4 Omega Network

### a) Structure
Inputs/outputs labeled in binary (00–11). Two stages (log2 4 = 2), each stage is a 2×2 switch. Between stages, apply perfect shuffle.

### b) Metrics
- Degree: 2 (each node connects to 2 possible paths)
- Diameter: 2 stages → 2 hops
- Bisection bandwidth: 2 links
- Edge connectivity: 1 (single edge failure can disconnect a path)
- Stages: 2
- Switches: 4 (2 per stage)

---

## Task 3 — Execution Time

Let instruction count = `I`, memory accesses = `M`, miss rate = `r`, miss penalty = `P` cycles.
Total cycles = `I + M * r * P`.
Execution time = cycles / clock rate.

### App A (I=2e9, M=1e9)
- 64kB: r=0.08
- 128kB: r=0.06
- 256kB: r=0.04

### App B (I=1.5e9, M=0.9e9)
- 64kB: r=0.07
- 128kB: r=0.06
- 256kB: r=0.05

### App C (I=2e9, M=1.2e9)
- 64kB: r=0.09
- 128kB: r=0.07
- 256kB: r=0.06

### Results (seconds)

| System | A | B | C |
|---|---:|---:|---:|
| S1 (1GHz,64kB,15) | 3.20 | 2.44 | 3.62 |
| S2 (1GHz,128kB,15) | 2.90 | 2.31 | 3.26 |
| S3 (1GHz,256kB,15) | 2.60 | 2.18 | 2.99 |
| S4 (2GHz,64kB,25) | 2.60 | 1.99 | 2.96 |
| S5 (2GHz,128kB,25) | 2.35 | 1.90 | 2.67 |
| S6 (2GHz,256kB,25) | 2.10 | 1.78 | 2.44 |

**Observation:** higher cache reduces miss rate, and higher clock rate halves base time but larger miss penalty offsets it slightly.