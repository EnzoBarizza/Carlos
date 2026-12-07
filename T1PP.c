#include <stdio.h>
#include <string.h>

//Definição true e false para evitar confusão entre inteiros e booleanos
#define boolean int
#define TRUE    1
#define FALSE   0

//Definição dos tipos de carros
#define VType int
#define VMot  1
#define VCar  2
#define VSuv  3

//Opções
#define V_ADD    1
#define V_REMOVE 2
#define V_LIST   3
#define V_REPORT 4
#define V_QUIT   5
 
//Maximo de vagas
#define MAX_PSLOTS 10

//Descrição
/*
    1. Registrar entrada de veiculos
    2. Registrar saida de veiculos e valor a pagar
    3. Listar os veiculos no estacionamento
    4. Exibir relatório do dia (total e numero de veiculos)
    5. Sair do prog.
*/

//Variaveis globais
VType types[MAX_PSLOTS]        = {};
boolean occupied[MAX_PSLOTS]   = {};
char plates[MAX_PSLOTS][9]     = {};
int arrival[MAX_PSLOTS]        = {};
int type_frequency[3]          = {};
int total_v                    = 0;
float income                   = 0.0f;

//Preços dinâmicos
float mot_price, car_price, suv_price;

void tipoToString(char *buffer, VType type) {
    switch (type) {
        case VCar:
            strcpy(buffer, "Carro");
        break;
        case VMot:
            strcpy(buffer, "Moto");
        break;
        case VSuv:
            strcpy(buffer, "Caminhonete");
        break;
        default:
            strcpy(buffer, "Indeterminado");
        break;
    }
}

//Retorna -1 se não for encontrado veiculo com essa placa no estacionamento
int buscaPlaca(char str[9]) {
    for(int i = 0; i < MAX_PSLOTS; i++) {
        if(strcmp(plates[i], str) == 0) {
            return i;
        }
    }

    return -1;
}

//Retorna a vaga livre, ou -1 se não houverem vagas livres
int buscarVagaLivre() {
    int free_pslot = -1;

    for(int i = 0; i < MAX_PSLOTS; i++) {
        if(occupied[i] == FALSE) {
            free_pslot = i;
            break;
        }
    }

    return free_pslot;
}

//Registra a entrada
void registrarEntrada() {
    int free_pslot = buscarVagaLivre();

    if(free_pslot == -1) {
        printf("Não há vagas livres\n");
        return;
    }

    printf("----ENTRADA DE VEICULO----\n");
    printf("Placa: ");
    scanf("%s", plates[free_pslot]);
    printf("Tipo (1-Moto / 2-Carro / 3-Caminhonete): ");
    scanf("%d", &types[free_pslot]);
    //-1 pois VType é indexado por 1
    type_frequency[types[free_pslot] - 1]++;
    printf("Hora de entrada (0-23): ");
    scanf("%d", &arrival[free_pslot]);

    occupied[free_pslot] = TRUE;
    total_v++;

    printf("Veículo armazenado na vaga %d\n", free_pslot);
}

//Exibe menu
void exibirMenu() {
    printf("==== Sistema do estacionamento ====\n    1. Registrar entrada de veículo\n    2. Registrar saída de veículo e calcular valor a pagar\n    3. Listar veículos estacionados\n    4. Exibir relatório do dia\n    5. Sair do programa\n");   
}

//Calcula o valor devido
float calcularValor(VType type, int time) {
    //Ponteiro para o valor por hora
    float* vph = NULL;

    switch (type) {
        case VCar:
            vph = &car_price;
        break;
        case VMot:
            vph = &mot_price;
        break;
        case VSuv:
            vph = &suv_price;
        break;
    }

    return (*vph) * time;
}

//Calcula o tipo de veiculo que apareceu com maior frequencia, retorna -1 se todos os veiculos tiverem a mesma frequencia
VType maiorFrequência() {
    if((type_frequency[VCar - 1] == type_frequency[VMot - 1]) && (type_frequency[VMot - 1] == type_frequency[VSuv - 1])) {
        return -1;
    }

    //Todos possuem -1 pois VType é indexado por 1 para facilitar o scanf
    int a = type_frequency[VCar - 1] > type_frequency[VMot - 1] ? VCar : VMot;
    int b = type_frequency[a - 1] > type_frequency[VSuv - 1] ? a : VSuv;

    return b;
}

void relatorioDoDia() {
    char buffer[16];
    tipoToString(buffer, maiorFrequência());

    printf("---- Relatório do Dia ----\n");
    printf("Receita do dia: R$ %0.2f\n", income);
    printf("Número de veiculos atendidos: %d\n", total_v);
    printf("Tipo de veiculo mais comum: %s\n", buffer);
}

//Registra saída
void registrarSaida() {
    char plate[9];
    int time;
    printf("----SAIDA DE VEICULO----\n");
    printf("Placa: ");
    scanf("%s", plate);
    int i = buscaPlaca(plate);

    if(i == -1) {
        printf("Não foi encontrado veiculo com esta placa no estacionamento\n");
        return;
    }

    printf("Horário da saída (0-23): ");
    scanf("%d", &time);

    if(time < arrival[i]) {
        time += 24;
    } else {
        time -= arrival[i];
    }

    printf("Tempo total: %d hora(s)\n", time);

    float total = calcularValor(types[i], time);
    income += total;
    printf("Valor a pagar: R$ %0.2f\n", total);
    occupied[i] = FALSE;
}

//Lista veículos
void listarVeiculos() {
    for(int i = 0; i < MAX_PSLOTS; i++) {
        printf("----------------\n");
        if(occupied[i] == TRUE) {
            char typename[16];
            tipoToString(typename, types[i]);
            printf("Número: %d\n", i);
            printf("Placa: %s\n", plates[i]);
            printf("Tipo: %s\n", typename);
            printf("Horário de entrada: %d\n", arrival[i]);
        } else {
            printf("A vaga de número %d está livre\n", i);
        }
    }
    printf("----------------\n");
}

int main() {
    boolean should_close = FALSE;

    printf("Informe o valor da motocicleta: ");
    scanf("%f", &mot_price);
    printf("Informe o valor do carro: ");
    scanf("%f", &car_price);
    printf("Informe o valor da caminhonete: ");
    scanf("%f", &suv_price);

    do {
        exibirMenu();
        int option;
        printf("> ");
        scanf("%d", &option);
    
        switch (option) {
            case V_ADD:
                registrarEntrada();
            break;
            case V_REMOVE:
                registrarSaida();
            break;
            case V_LIST:
                listarVeiculos();
            break;
            case V_REPORT:
                relatorioDoDia();
            break;
            case V_QUIT:
                should_close = TRUE;
            break;
            default:
            break;
        } 
    } while(!should_close);

    return 0;
}