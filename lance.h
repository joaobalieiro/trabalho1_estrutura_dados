#ifndef TRABALHO_ED_1_2_LANCE_H
#define TRABALHO_ED_1_2_LANCE_H

// Estrutura para armazenar informações de um lance
typedef struct Lance {
    char usuario[50];
    float valor;
} Lance;

// Estrutura de nó para a pilha de lances
typedef struct NoPilhaLance {
    Lance *lance;
    struct NoPilhaLance *prox;
} NoPilhaLance;

// Estrutura para a pilha de lances
typedef struct PilhaLances {
    NoPilhaLance *topo;
} PilhaLances;

// Função para criar um novo lance
Lance* criar_lance(const char *usuario, float valor);

// Função para liberar a memória alocada para um lance
void liberar_lance(Lance *lance);

// Função para criar uma nova pilha de lances
PilhaLances* criar_pilha_lances();

// Função para liberar a memória alocada para a pilha de lances
void liberar_pilha_lances(PilhaLances *pilha);

// Função para empilhar um lance na pilha de lances
int empilhar_lance(PilhaLances *pilha, Lance *lance);

// Função para desempilhar o lance do topo da pilha de lances
Lance* desempilhar_lance(PilhaLances *pilha);

#endif //TRABALHO_ED_1_2_LANCE_H
