#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int codigo;
    int bytes;
    int num_paginas;
    unsigned char* memoria_logica;
    int* tabela_paginas;
} Processo;

// Configurações ajustáveis
int TAM_MEMORIA_FISICA;
int TAM_PAGINA;
int LIMITE_PROCESSO;

// Recursos globais
unsigned char* area_fisica;
int* quadros_livres;

Processo lista_processos[10];
int total_processos = 0;

void exibir_tabela_paginas(int codigo) {
    for (int i = 0; i < total_processos; i++) {
        if (lista_processos[i].codigo == codigo) {
            printf("\nProcesso %d (%d bytes, %d paginas)\n", codigo, lista_processos[i].bytes, lista_processos[i].num_paginas);
            for (int j = 0; j < lista_processos[i].num_paginas; j++) {
                printf("Pagina %d -> Quadro %d\n", j, lista_processos[i].tabela_paginas[j]);
            }
            return;
        }
    }
    printf("Processo %d nao encontrado.\n", codigo);
}

void preparar_memoria() {
    for (int i = 0; i < TAM_MEMORIA_FISICA; i++)
        area_fisica[i] = 0;
    for (int i = 0; i < TAM_MEMORIA_FISICA / TAM_PAGINA; i++)
        quadros_livres[i] = 1;
}

void exibir_memoria() {
    int livres = 0;
    for (int i = 0; i < TAM_MEMORIA_FISICA / TAM_PAGINA; i++)
        if (quadros_livres[i]) livres++;

    printf("\nMemoria livre: %.2f%%\n", (livres * 100.0) / (TAM_MEMORIA_FISICA / TAM_PAGINA));

    for (int i = 0; i < TAM_MEMORIA_FISICA; i++) {
        printf("%3d ", area_fisica[i]);
        if ((i + 1) % TAM_PAGINA == 0) printf("\n");
    }
}

void alocar_processo(int codigo, int bytes) {
    if (bytes > LIMITE_PROCESSO) {
        printf("Erro: processo maior que o permitido (%d bytes).\n", LIMITE_PROCESSO);
        return;
    }

    int paginas = (bytes + TAM_PAGINA - 1) / TAM_PAGINA;
    int quadros_necessarios = paginas;
    int disponiveis = 0;

    for (int i = 0; i < TAM_MEMORIA_FISICA / TAM_PAGINA; i++)
        if (quadros_livres[i]) disponiveis++;

    if (disponiveis < quadros_necessarios) {
        printf("Erro: memoria insuficiente (%d quadros livres, %d necessarios).\n", disponiveis, quadros_necessarios);
        return;
    }

    Processo novo;
    novo.codigo = codigo;
    novo.bytes = bytes;
    novo.num_paginas = paginas;
    novo.memoria_logica = malloc(bytes);
    novo.tabela_paginas = malloc(sizeof(int) * paginas);

    for (int i = 0; i < bytes; i++)
        novo.memoria_logica[i] = rand() % 256;

    int pag = 0;
    for (int i = 0; i < TAM_MEMORIA_FISICA / TAM_PAGINA && pag < paginas; i++) {
        if (quadros_livres[i]) {
            quadros_livres[i] = 0;
            novo.tabela_paginas[pag] = i;

            for (int j = 0; j < TAM_PAGINA && (pag * TAM_PAGINA + j) < bytes; j++) {
                area_fisica[i * TAM_PAGINA + j] = novo.memoria_logica[pag * TAM_PAGINA + j];
            }

            pag++;
        }
    }

    lista_processos[total_processos++] = novo;
    printf("Processo %d alocado com sucesso.\n", codigo);
}

int main() {
    printf("==== CONFIGURACAO DO SISTEMA ====\n");
    printf("Tamanho da memoria fisica (bytes, potencia de 2): ");
    scanf("%d", &TAM_MEMORIA_FISICA);
    printf("Tamanho da pagina/quadro (bytes, potencia de 2): ");
    scanf("%d", &TAM_PAGINA);
    printf("Tamanho maximo de um processo (bytes): ");
    scanf("%d", &LIMITE_PROCESSO);

    area_fisica = malloc(TAM_MEMORIA_FISICA);
    quadros_livres = malloc(sizeof(int) * (TAM_MEMORIA_FISICA / TAM_PAGINA));
    preparar_memoria();

    int opcao;
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1 - Exibir Memoria\n");
        printf("2 - Alocar Processo\n");
        printf("3 - Ver Tabela de Paginas\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        int codigo, bytes;
        switch (opcao) {
            case 0:
                printf("Encerrando...\n");
                return 0;
            case 1:
                exibir_memoria();
                break;
            case 2:
                printf("ID do processo: ");
                scanf("%d", &codigo);
                printf("Tamanho do processo (bytes): ");
                scanf("%d", &bytes);
                alocar_processo(codigo, bytes);
                break;
            case 3:
                printf("ID do processo: ");
                scanf("%d", &codigo);
                exibir_tabela_paginas(codigo);
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }

    return 0;
}