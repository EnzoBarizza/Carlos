#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FALSE 0
#define TRUE 1

#define MAX_SLOTS 10
#define PLATE_SIZE 9

#define STATE_FILE "estacionamento.bin"
#define REPORT_FILE "relatorio.txt"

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
    T_EXIT, T_INVALID
} RegistryType;

typedef struct {
    boolean occupied;
    VType type;
    char plate[PLATE_SIZE];
    int arrival;
} Vehicle;

typedef struct {
    RegistryType type;
    int hour;
    union {
        struct {
            char plate[PLATE_SIZE];
            VType type;
            int arrival;
            int exit_time;
            int spent;
            float price;
        } exit;
        struct {
            char plate[PLATE_SIZE];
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
boolean          read_state                      = FALSE;

void registrarPrecoVeiculos() {
    printf("Preço das motos: ");
    scanf("%f", &mot_price);
    printf("Preço dos carros: ");
    scanf("%f", &car_price);
    printf("Preço das SUVs: ");
    scanf("%f", &suv_price);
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


boolean validaHora(int h) {
    return (h <= 23 && h >= 0);
}

//Exibe menu
void exibirMenu() {
    printf("==== Sistema do estacionamento ====\n    1. Registrar entrada de veículo\n    2. Registrar saída de veículo e calcular valor a pagar\n    3. Listar veículos estacionados\n    4. Exibir relatório do dia\n    5. Consultar Histórico\n    6. Sair do programa\n");   
}

//Calcula o tipo de veiculo que apareceu com maior frequencia, retorna -1 se todos os veiculos tiverem a mesma frequencia
VType maiorFrequência() {
    if((type_frequency[V_CAR] == type_frequency[V_MOT]) && (type_frequency[V_MOT] == type_frequency[V_SUV])) {
        return -1;
    }

    int a = type_frequency[V_CAR] > type_frequency[V_MOT] ? V_CAR : V_MOT;
    int b = type_frequency[a] > type_frequency[V_SUV] ? a : V_SUV;

    return b;
}

void relatorioDoDia() {
    char buffer[16];
    tipoToString(buffer, maiorFrequência());

    printf("---- Relatório do Dia ----\n");
    printf("Receita do dia: R$ %0.2f\n", income);
    printf("Número de veiculos atendidos: %d\n", total_vehicles);
    printf("Tipo de veiculo mais comum: %s\n", buffer);
}

void estadoSalvarBin() {
    FILE* file = fopen(STATE_FILE, "wb");
    if(file == NULL) {
        printf("Erro ao salvar o estado\n");
        return;
    }
    fwrite(&car_price, sizeof(car_price), 1, file);
    fwrite(&mot_price, sizeof(mot_price), 1, file);
    fwrite(&suv_price, sizeof(suv_price), 1, file);
    fwrite(&total_vehicles, sizeof(total_vehicles), 1, file);
    fwrite(&income, sizeof(income), 1, file);
    fwrite(type_frequency, sizeof(int), 3, file);
    fwrite(&history_size, sizeof(history_size), 1, file);
    fwrite(history, sizeof(HistoryRegistry), history_size, file);
    fclose(file);
}

void estadoLerBin() {
    FILE* file = fopen(STATE_FILE, "rb");
    if(file == NULL) {
        printf("Não foi encontrado um arquivo de estado.\n");
        return;
    }

    printf("Um arquivo de estado foi encontrado, deseja carrega-lo? (S/N): ");
    char s[2];
    scanf("%1s", s);

    if(strcmp("S", s) == 0 || strcmp("s", s) == 0) {
        fread(&car_price, sizeof(car_price), 1, file);
        fread(&mot_price, sizeof(mot_price), 1, file);
        fread(&suv_price, sizeof(suv_price), 1, file);
        fread(&total_vehicles, sizeof(total_vehicles), 1, file);
        fread(&income, sizeof(income), 1, file);
        fread(type_frequency, sizeof(int), 3, file);
        fread(&history_size, sizeof(history_size), 1, file);
        history_capacity = history_size;
        history = malloc(sizeof(HistoryRegistry) * history_size);
        fread(history, sizeof(HistoryRegistry), history_capacity, file);
        printf("Estado carregado: %d Veículos atendidos, R$ %0.2f arrecadados, %d registros\n", total_vehicles, income, history_size);
        read_state = TRUE;
    }

    fclose(file);
}

void historicoAnexar(const HistoryRegistry *reg) {
    if(history_capacity == 0) {
        history = malloc(2 * sizeof(HistoryRegistry));
    }

    if(history_capacity < history_size + 1) {
        history = realloc(history, history_capacity * 2);
    }

    memcpy(history + history_size, reg, sizeof(HistoryRegistry));
    history_size++;
}

void gerarRelatorioTexto(FILE* file) {
    fprintf(file, "RELATÓRIO DO DIA\n");
    fprintf(file, "Total arrecado: R$ %0.2f\n", income);
    fprintf(file, "Veiculos atendidos: %d\n", total_vehicles);
    VType most_frequent = maiorFrequência();
    char buf[16];
    tipoToString(buf, most_frequent);
    int freq = 0;
    if(most_frequent != -1) {
        freq = type_frequency[most_frequent];
    }
    fprintf(file, "Tipo mais frequente: %s (%d)\n", buf, freq);

    fprintf(file, "SAIDAS\n");
    for(int i = 0; i < history_size; i++) {
        HistoryRegistry reg = history[i];
        if(reg.type == T_EXIT) {
            char buffer[16];
            tipoToString(buffer, reg.exit.type);
            fprintf(file, "%dh  %s  %s  Entrada %dh  Saída %dh  %dh  R$ %0.2f\n", 
                reg.hour,
                reg.exit.plate,
                buffer,
                reg.exit.arrival,
                reg.exit.exit_time,
                reg.exit.spent,
                reg.exit.price
            );
        }
    };

    fprintf(file, "CANCELAMENTOS\n");
    for(int i = 0; i < history_size; i++) {
        HistoryRegistry reg = history[i];
        if(reg.type == T_INVALID) {
            fprintf(file, "%dh  %s  %s\n", reg.hour, reg.invalid.plate, reg.invalid.reason);
        }
    }
}

void historicoLiberar() {
    free(history);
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
    int hora;
    printf("Hora de entrada (0-23): ");
    scanf("%d", &hora);
    if(validaHora(hora)) {
        slots[free_pslot].arrival = hora;
    } else {
        printf("Hora inválida, cancelando...\n");
        return;
    }
    printf("Placa: ");
    scanf("%8s", slots[free_pslot].plate);
    printf("Tipo (1-Moto / 2-Carro / 3-Caminhonete): ");
    scanf("%d", &slots[free_pslot].type);
    slots[free_pslot].type--; //Arrumar o indexamento do enum
    type_frequency[slots[free_pslot].type]++;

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

    printf("Hora de saída (0-23): ");
    scanf("%d", &time);
    if(!validaHora(time)) {
        printf("Hora inválida, cancelando...\n");
        return;
    }

    printf("Placa: ");
    scanf("%8s", plate);
    int i = buscaPlaca(plate);

    if(i == -1) {
        printf("Não foi encontrado veiculo com esta placa no estacionamento\n");
        HistoryRegistry reg = {
            .type = T_INVALID,
            .hour = time,
            .invalid = {
                .reason = "Placa inválida"
            } 
        };
        memcpy(reg.invalid.plate, plate, PLATE_SIZE);
        historicoAnexar(&reg);
        return;
    }

    int spent;

    if(time < slots[i].arrival) {
        spent = time + 24;
    } else {
        spent = time - slots[i].arrival;
    }

    printf("Tempo total: %d hora(s)\n", spent);

    float total = calcularValor(slots[i].type, spent);
    income += total;
    printf("Valor a pagar: R$ %0.2f\n", total);
    slots[i].occupied = FALSE;

    HistoryRegistry reg = {
        .type = T_EXIT,
        .hour = time,
        .exit = {
            .exit_time = time,
            .arrival = slots[i].arrival,
            .price = total,
            .spent = spent,
            .type = slots[i].type,
        }
    };
    memcpy(reg.exit.plate, plate, PLATE_SIZE);
    historicoAnexar(&reg);
}

int main() {
    boolean should_exit = FALSE;

    history = malloc(sizeof(HistoryRegistry) * 10);
    history_capacity = 10;

    printf("Bem vindo ao sistema de estacionamento\n");
    estadoLerBin();
    if(!read_state) {
        registrarPrecoVeiculos();
    }
    exibirMenu();
    while (!should_exit) {
        fflush(stdout);
        Options opt;
        printf("> ");
        scanf("%d", &opt);
        switch (opt - 1) {
            case O_ADD:
                registrarEntrada();
                break;
            case O_EXIT:
                registrarSaida();
                break;
            case O_LIST:
                listarVeiculos();
                break;
            case O_REPORT:
                relatorioDoDia();
                break;
            case O_HISTORY:
                gerarRelatorioTexto(stdout);
                break;
            case O_QUIT:
                estadoSalvarBin();
                FILE* file = fopen(REPORT_FILE, "w");
                gerarRelatorioTexto(file);
                fclose(file);
                should_exit = TRUE;
                historicoLiberar();
                break;
        }
    }
}