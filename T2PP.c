#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FALSE 0
#define TRUE 1

#define MAX_SLOTS 10

typedef int boolean;

typedef enum {
    V_MOT,
    V_CAR,
    V_SUV
} VType;

typedef enum {
    O_ADD,
    O_EXIT,
    O_LIST,
    O_REPORT,
    O_HISTORY,
    O_QUIT
} Options;

typedef enum {
    H_EXIT, H_INVALID
} RegistryType;

typedef struct {
    boolean occupied;
    VType type;
    char plate[8];
    int arrival;
} Vehicle;

typedef struct {
    RegistryType type;
    int hour;
    union {
        struct {
            char plate[8];
            VType type;
            int arrival;
            int exit;
            int spent;
            float price;
        } exit;
        struct {
            char plate[8];
            char reason[64];
        } invalid;
    };
} HistoryRegistry;

Vehicle          slots[MAX_SLOTS]                = {0};
float            income                          = 0.0f;
int              total_vehicles                  = 0;
float            car_price, mot_price, suv_price = 0;
int              type_frequency[3]               = {};
HistoryRegistry *history                         = NULL;
int              history_size                    = 0;
int              history_capacity                = 0;

//Exibe menu
void exibirMenu() {
    printf("==== Sistema do estacionamento ====\n    1. Registrar entrada de veículo\n    2. Registrar saída de veículo e calcular valor a pagar\n    3. Listar veículos estacionados\n    4. Exibir relatório do dia\n    5.Consultar Histórico\n    6. Sair do programa\n");   
}

void historicoAnexar(const HistoryRegistry *reg) {
    if(history_capacity == 0) {
        history = malloc(2 * sizeof(HistoryRegistry));
    }

    if(history_capacity < history_size + 1) {
        history = realloc(history, history_capacity * 2);
    }
}

//Retorna a vaga livre, ou -1 se não houverem vagas livres
int buscarVagaLivre() {
    int free_slot = -1;

    for(int i = 0; i < MAX_SLOTS; i++) {
        if(slots[i].occupied == FALSE) {
            free_slot = i;
            break;
        }
    }

    return free_slot;
}

//Calcula o valor devido
float calcularValor(VType type, int time) {
    //Ponteiro para o valor por hora
    float* vph = NULL;

    switch (type) {
        case V_CAR:
            vph = &car_price;
        break;
        case V_MOT:
            vph = &mot_price;
        break;
        case V_SUV:
            vph = &suv_price;
        break;
    }

    return (*vph) * time;
}

void tipoToString(char *buffer, VType type) {
    switch (type) {
        case V_CAR:
            strcpy(buffer, "Carro");
        break;
        case V_MOT:
            strcpy(buffer, "Moto");
        break;
        case V_SUV:
            strcpy(buffer, "Caminhonete");
        break;
        default:
            strcpy(buffer, "Indeterminado");
        break;
    }
}

//Lista veículos
void listarVeiculos() {
    for(int i = 0; i < MAX_SLOTS; i++) {
        printf("----------------\n");
        if(slots[i].occupied == TRUE) {
            char typename[16];
            tipoToString(typename, slots[i].type);
            printf("Número: %d\n", i);
            printf("Placa: %s\n", slots[i].plate);
            printf("Tipo: %s\n", typename);
            printf("Horário de entrada: %d\n", slots[i].arrival);
        } else {
            printf("A vaga de número %d está livre\n", i);
        }
    }
    printf("----------------\n");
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
    scanf("%s", slots[free_pslot].plate);
    printf("Tipo (1-Moto / 2-Carro / 3-Caminhonete): ");
    scanf("%d", &slots[free_pslot].type);
    slots[free_pslot].type--; //Arrumar o indexamento do enum
    type_frequency[slots[free_pslot].type]++;
    printf("Hora de entrada (0-23): ");
    scanf("%d", &slots[free_pslot].arrival);

    slots[free_pslot].occupied = TRUE;
    total_vehicles++;

    printf("Veículo armazenado na vaga %d\n", free_pslot);
}

//Retorna -1 se não for encontrado veiculo com essa placa no estacionamento
int buscaPlaca(char str[9]) {
    for(int i = 0; i < MAX_SLOTS; i++) {
        if(strcmp(slots[i].plate, str) == 0) {
            return i;
        }
    }

    return -1;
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

    if(time < slots[i].arrival) {
        time += 24;
    } else {
        time -= slots[i].arrival;
    }

    printf("Tempo total: %d hora(s)\n", time);

    float total = calcularValor(slots[i].type, time);
    income += total;
    printf("Valor a pagar: R$ %0.2f\n", total);
}