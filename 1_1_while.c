#include <stdio.h>

int main() {
  int i = 1, soma = 0;
  while (i <= 5) {
    printf("i (antes): %d\n", i);
    soma = soma + i;
    printf("soma (deposis): %d\n", soma);
    i = i + 1;
    printf("i (depois): %d\n", i);
  }
  printf("%d\n", soma);
}
