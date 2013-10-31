# Exercise 2 — Parallelism Concepts

## Task 1 — Laundry Pipeline

**a) Serial (one task at a time)**
Each load needs 1h wash + 1h dry + 1h iron = 3h.
For 5 loads serially: **5 × 3h = 15h**.

**b) Data decomposition (helpers each do full pipeline)**
Distribute 5 loads to 5 helpers. Each helper does wash+dry+iron = 3h.
All finish in **3h** (assuming enough helpers).

**c) Task parallelism (pipeline on one person)**
You can overlap stages: while load 1 dries, load 2 washes, load 0 irons.
Pipeline length = 3 stages, throughput = 1 load/hour after fill.
Total time = fill (2h) + 5 loads = **7h**.
This is **pipeline parallelism**.

---

## Task 2 — Sum of 8 numbers (t_c for comm, t_a for add)

We use tree-reduction with neighbor communication.

**a) Circle of 8**
Best strategy: pairwise reduce along ring (log2 steps not possible in ring without extra hops). Minimum steps = 3 reduction rounds with neighbor communication.
- Round 1: 4 adds, 1 hop each → t_c + t_a
- Round 2: 2 adds, 2 hops each → 2 t_c + t_a
- Round 3: 1 add, 4 hops → 4 t_c + t_a

Total: **(1+2+4)t_c + 3 t_a = 7 t_c + 3 t_a**.

**b) Two rows of 4**
We can reduce each row in 2 steps, then combine row results.
- Row reduction: 2 rounds → (1+2)t_c + 2 t_a = 3 t_c + 2 t_a
- Combine the two row sums with 1 hop → t_c + t_a

Total: **4 t_c + 3 t_a**.

---

## Task 3 — Divide & Conquer Pseudocode

```c
Solution solve(Problem P) {
  if (baseCase(P))
    return directSolve(P);
  else {
    Problem subProblems[N];
    Solution subSolutions[N];

    subProblems = split(P);
    for (int i = 0; i < N; i++)
      subSolutions[i] = solve(subProblems[i]);

    return merge(subSolutions);
  }
}
```