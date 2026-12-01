#include <stdio.h>

void square_area() {
  float square_side;
  printf("Tamanho do lado ");
  scanf("%f", &square_side);
  printf("Área do quadrado: %.2f\n", (square_side * square_side));

}

void average() {
  float m, n, o;
  scanf("%f %f %f", &m, &n, &o);
  float average = (m + n + o) / 3;
  printf("Média: %.2f\n", average);
}

void weighted_average() {
  float m, n, o, p, q, r;
  printf("Entre 3 notas: ");
  scanf("%f %f %f", &m, &n, &o);
  printf("Entre respectivamente o peso das 3 notas: ");
  scanf("%f %f %f", &p, &q, &r);
  printf("Média ponderada: %f", (m*p + n*q + o*r)/(p+q+r));
}

int main() {
  int function;
  printf("1 - Área do quadrado\n2 - Média de 3 notas\n3 - Média ponderada de 3 notas\n4 - Aumento de 25%% no salario\n");
  printf("Qual programa: ");
  scanf("%d", &function);

  switch (function) {
    case 1:
      square_area();
      break;
    case 2:
      average();
      break;
    case 3:
      weighted_average();
      break;
    case 4:
      printf("Salário: ");
      float wage;
      scanf("%f", &wage);
      printf("Salário corrigido: %.2f\n", wage * 1.25f);
      break;
  }
}
