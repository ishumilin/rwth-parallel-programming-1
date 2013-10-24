# Exercise 1 — C Basics + Memory Errors

## Task 1 — Short Answers

**a)** `if (s1 == s2)` compares **pointers**, not string contents. Use `strcmp(s1, s2) == 0` to compare content.

**b)** Invalid identifiers: `great c` (space), `mike.car` (dot), `invalid` (reserved? actually valid), `2str` (starts with digit). `MAXSIZE`, `Flag`, `invalid` are valid. So invalid: `great c`, `mike.car`, `2str`.

**c)** `argv` is an array of pointers to `char`, i.e. `char *argv[]` or equivalently `char **argv`.

**d)** `A[index++] = result;` writes at current index, then increments. `A[++index] = result;` increments first and writes at next index. **Not equivalent**.

**e)** The expression uses the comma operator. First `a = 2*3` → `a = 6`. Then evaluates `a*5` → `30`, assigned to `i`. Final `a+6` is ignored. **Result:** `a = 6`, `i = 30`.

## Task 2 — Implement `strcpy`
Source: `src/strcpy.c`

```c
char *my_strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++)) {
        ;
    }
    return dest;
}
```

## Task 3 — Memory Errors

### a) Errors
1. **Wrong allocation size**: `malloc(N)` should be `malloc(N * sizeof(int))`.
2. **Out-of-bounds loop**: loops start at `i = 1` and go `i <= N`, accessing `array[N]` which is out of bounds. Must use `i = 0` to `i < N`.
3. **`printarray` uses 1-based indexing** causing out-of-bounds access.
4. **Shallow copy + double free**: `vec2 = vec1;` causes both pointers to point to same block, then `free(vec1)` makes `vec2` dangling; `free(vec2)` double-frees.

### b) Fixed Version
Source: `src/memory_fixed.c`

Key fixes:
- allocate `N * sizeof(int)`
- use 0-based loops
- allocate `vec2` and copy values

## How to run
```bash
gcc src/strcpy.c -o output/strcpy
./output/strcpy

gcc src/memory_fixed.c -o output/memory_fixed
./output/memory_fixed
```

## Output
See `output/` directory.