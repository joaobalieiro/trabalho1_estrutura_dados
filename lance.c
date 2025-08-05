// João Pedro Pereira Balieiro 12676615

#include <stdlib.h>
#include <string.h>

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
Lance* criar_lance(const char *usuario, float valor) {
    Lance *lance = (Lance *)malloc(sizeof(Lance));
    if (lance) {
        strncpy(lance->usuario, usuario, 50);
        lance->valor = valor;
    }
    return lance;
}

// Função para liberar a memória alocada para um lance
void liberar_lance(Lance *lance) {
    if (lance) {
        free(lance);
    }
}

// Função para criar uma nova pilha de lances
PilhaLances* criar_pilha_lances() {
    PilhaLances *pilha = (PilhaLances *)malloc(sizeof(PilhaLances));
    if (pilha) {
        pilha->topo = NULL;
    }
    return pilha;
}

// Função para liberar a memória alocada para a pilha de lances
void liberar_pilha_lances(PilhaLances *pilha) {
    if (pilha) {
        NoPilhaLance *atual = pilha->topo;
        while (atual) {
            NoPilhaLance *temp = atual;
            atual = atual->prox;
            liberar_lance(temp->lance);
            free(temp);
        }
        free(pilha);
    }
}

// Função para empilhar um lance na pilha de lances
int empilhar_lance(PilhaLances *pilha, Lance *lance) {
    if (!pilha || !lance) return 0;

    NoPilhaLance *novo = (NoPilhaLance *)malloc(sizeof(NoPilhaLance));
    if (!novo) return 0;

    novo->lance = lance;
    novo->prox = pilha->topo;
    pilha->topo = novo;

    return 1;
}

// Função para desempilhar o lance do topo da pilha de lances
Lance* desempilhar_lance(PilhaLances *pilha) {
    if (!pilha || !pilha->topo) return NULL;

    NoPilhaLance *temp = pilha->topo;
    Lance *lance = temp->lance;
    pilha->topo = temp->prox;

    free(temp);
    return lance;
}
