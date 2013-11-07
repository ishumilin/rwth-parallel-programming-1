# Exercise 3 — Performance + PRAM + Topology

## Task 1 — Amdahl & Parallel Speedup

### a) Hardware design alternatives
Floating-point time = 60% of runtime. sqrt is 25% of FP ⇒ 0.25 × 0.60 = **15%** total.

**Option 1**: speed all FP by 1.5 → FP time becomes 0.60 / 1.5 = 0.40.
Total = 0.40 + 0.40 (other) = 0.80 → **speedup 1 / 0.80 = 1.25**.

**Option 2**: speed sqrt by 8 → sqrt portion 0.15 / 8 = 0.01875.
New total = (0.60 - 0.15) + 0.01875 + 0.40 = 0.86875.
Speedup = 1 / 0.86875 ≈ **1.151**.

✅ **Better option: speed up all FP (1.25×).**

### b) Parallelization
Speedup on 16 CPUs with 90% parallelizable:

\[ S = \frac{1}{(1-p)+p/16} = \frac{1}{0.1 + 0.9/16} = \frac{1}{0.15625} = 6.4 \]

To achieve speedup 10:
\[ 10 = \frac{1}{(1-p)+p/16} \Rightarrow (1-p)+p/16 = 0.1 \]
\[ 1 - p + p/16 = 0.1 \Rightarrow 1 - 15p/16 = 0.1 \]
\[ 15p/16 = 0.9 \Rightarrow p = 0.96 \]

**Need 96% parallelizable.**

---

## Task 2 — PRAM CRCW

### a)
Program sets `M[N]` to 1 if **any** `M[i] == 42` (parallel check).
This is a parallel OR reduction in **O(1)** time with CRCW.
Use **common** or **arbitrary** write mode since all writes are value 1.

### b) Sorted check in 2 lines
```c
M[N] = 1;
if (i < N-1 && M[i] > M[i+1]) M[N] = 0;
```
If any adjacent pair is out of order, set `M[N]=0`.

---

## Task 3 — Topology Metrics

Let link BW = 100 Mb/s, latency per hop = 10 ns, cost/link = 20 €.

### a) Ring of 8
- Degree: 2
- Diameter: 4 hops → 40 ns
- Bisection bandwidth: 2 links → 200 Mb/s
- Edge connectivity: 2
- Links: 8 → cost 160 €

### b) 4×4 2D Torus
- Degree: 4
- Diameter: 4 hops (2+2) → 40 ns
- Bisection bandwidth: 4 links → 400 Mb/s
- Edge connectivity: 4
- Links: 32 → cost 640 €

### c) 3D Cube (2×2×2)
- Degree: 3
- Diameter: 3 hops → 30 ns
- Bisection bandwidth: 4 links → 400 Mb/s
- Edge connectivity: 3
- Links: 12 → cost 240 €

---

## Task 4 — Emulation

**Message passing on shared memory:**
Use shared buffers + locks/condition variables. Each “send” writes into a mailbox and signals receiver.

**Shared memory on message passing:**
Simulate global memory with distributed copies + explicit updates (e.g., DSM). Requires coherence.

**Harder:** shared memory on message passing, because coherence and consistency are complex.