#include <stdio.h>

int main() {
  int i = 0, sum = 0;

  while (1) {
    int n;
    printf("Digite um número (0 para encerrar): ");
    scanf("%d", &n);
    printf("\n");

    if(n < 0) {
      continue;
    } else if (n == 0) {
      break;
    } else {
      i++;
      sum += n;
    }
  }
  
  printf("Quantidade: %d\n", i);
  printf("Soma: %d\n", sum);
}
