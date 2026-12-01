#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    printf("Indique a quantidade de elementos: ");
    scanf("%d", &n);

    if(n <= 0 || n > 50) {
        printf("Quantidade de elementos invalida");
        return -1;
    }

    int *vetor = (int*) malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        printf("Informe o elemento %d: ", i);
        scanf("%d", &vetor[i]);
    }

    float soma;
    for(int i = 0; i < n; i++) {
        soma += vetor[i];
    }

    printf("Média: %0.2f\n", soma);
    free(vetor);
}

int* uniao(int* u, int* v, size_t su, size_t sv, int* nelem) {
    int* uv = (int*) malloc((su + sv) * sizeof(int));
    int *p = uv;

    while(su + sv > 0) {
        if(su == 0) {
            *(p++) = *(v++);
            sv--; 
        } else if(sv == 0) {
            *(p++) = *(u++);
            su--;
        } else {
            
        }
    }
}