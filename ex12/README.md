# Exercise 12 — OpenMP Tasks + Threadprivate

## Task 1 — Concepts
**a)** `threadprivate` makes a global/static variable private to each thread across parallel regions.
**b)** Lexical extent: region of code text; dynamic extent: runtime execution including nested calls.
**c)** Data race: two threads access same memory without sync and at least one write.

## Task 2 — Fix parallel for
Error: the `for` loop must be directly associated with the pragma; the `{}` block is invalid. Remove the outer braces and place the loop right after the pragma.

## Task 3 — Linked list count with tasks
See `src/count_good.c`.

## Task 4 — Parallel Fibonacci
See `src/fibonacci.c` (task-based version).