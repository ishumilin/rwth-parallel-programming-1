#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct item {
  int value;
  struct item *next;
} item_t;

static int is_good(item_t *item) {
  return item->value % 2 == 0;
}

static int count_good_seq(item_t *item) {
  int n = 0;
  while (item) {
    if (is_good(item)) {
      n++;
    }
    item = item->next;
  }
  return n;
}

static void count_task(item_t *item, int *result) {
  if (!item) return;
  if (item->next == NULL) {
    if (is_good(item)) {
      #pragma omp atomic
      (*result)++;
    }
    return;
  }

  item_t *fast = item->next;
  item_t *slow = item;
  while (fast && fast->next) {
    fast = fast->next->next;
    slow = slow->next;
  }
  item_t *mid = slow->next;
  slow->next = NULL;

  #pragma omp task
  count_task(item, result);
  #pragma omp task
  count_task(mid, result);
}

int main(void) {
  const int n = 20;
  item_t *head = NULL;
  for (int i = 0; i < n; i++) {
    item_t *node = malloc(sizeof(item_t));
    node->value = i;
    node->next = head;
    head = node;
  }

  int result = 0;
  #pragma omp parallel
  {
    #pragma omp single
    count_task(head, &result);
  }

  printf("Parallel count: %d\n", result);
  printf("Sequential count: %d\n", count_good_seq(head));

  while (head) {
    item_t *tmp = head;
    head = head->next;
    free(tmp);
  }

  return 0;
}