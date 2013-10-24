#include <stdio.h>

char *my_strcpy(char *dest, const char *src) {
  char *d = dest;
  while ((*d++ = *src++)) {
    ;
  }
  return dest;
}

int main(void) {
  char src[] = "Parallel Programming";
  char dest[64];

  my_strcpy(dest, src);
  printf("source: %s\n", src);
  printf("dest  : %s\n", dest);
  return 0;
}