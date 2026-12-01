#include <stdio.h>

int main() {
  float horas_percorridas, velocidade_media;

  printf("Quanto tempo durou a viagem, em horas: ");
  scanf("%f", &horas_percorridas);
  printf("Velocidade média da viagem em km/h: ");
  scanf("%f", &velocidade_media);

  float D = horas_percorridas * velocidade_media;
  float L = D / 12;

  printf("\nDistancia percorrida: %02.f km\nCombustivel consumido: %02.f L\n", D, L);
}
