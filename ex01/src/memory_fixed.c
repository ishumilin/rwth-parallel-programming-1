#include <stdio.h>
#include <stdlib.h>

/* Print array with N elements */
static void print_array(const int *array, unsigned n) {
  for (unsigned i = 0; i < n; i++) {
    printf("Element %u: %d\n", i, array[i]);
  }
}

/* Increment each array element by one */
static void inc_array(int *array, unsigned n) {
  while (n--) {
    ++(*array++);
  }
}

int main(void) {
  const unsigned n = 42;
  int *vec1 = malloc(n * sizeof(int));
  if (!vec1) {
    perror("malloc vec1");
    return 1;
  }

  for (unsigned i = 0; i < n; i++) {
    vec1[i] = (int)i;
  }

  print_array(vec1, n);

  int *vec2 = malloc(n * sizeof(int));
  if (!vec2) {
    perror("malloc vec2");
    free(vec1);
    return 1;
  }

  for (unsigned i = 0; i < n; i++) {
    vec2[i] = vec1[i];
  }

  free(vec1);

  inc_array(vec2, n);
  print_array(vec2, n);

  free(vec2);
  return 0;
}