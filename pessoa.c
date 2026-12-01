#include <stdio.h>

typedef enum {
    masc,
    fem
} Sexo;

typedef enum {
    Solteiro,
    Casado,
    Separado,
    Viuvo
} EstadoCivil;

typedef struct {
    char nome[30];
    Sexo sexo;
    int idade;
    EstadoCivil estado_civil;
    int salario;
} Pessoa;

int main() {
    FILE* fd = fopen("pessoas.dat", "w");

    for(int i = 0; i < 15; i++) {
        Pessoa pessoa;
        printf("Digite o nome da pessoa: ");
        scanf(" %[^\n]s", pessoa.nome);
        printf("Digite o sexo da pessoa (Masculino: %d Feminino %d): ", masc, fem);
        scanf("%d", &pessoa.sexo);
        printf("Digite a idade da pessoa: ");
        scanf("%d", &pessoa.idade);
        printf("Digite o estado civil (0,1,2,3) -> (Solteiro, Casado, Separado, Viuvo): ");
        scanf("%d", &pessoa.estado_civil);
        printf("Digite o salário da pessoa: ");
        scanf(" %d", &pessoa.salario);
        fprintf(fd, "%s%d%d%d%d", pessoa.nome, pessoa.sexo, pessoa.idade, pessoa.estado_civil, pessoa.salario);
        
        fflush(fd);
    }

    fclose(fd);
}