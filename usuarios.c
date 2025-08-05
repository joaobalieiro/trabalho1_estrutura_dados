// João Pedro Pereira Balieiro 12676615

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nome[50];
    float lance;
} UsuarioLance;

// Estrutura do nó para armazenar o dado e o ponteiro para o próximo nó
typedef struct No {
    UsuarioLance dados;
    struct No *prox;
} No;

// Estrutura para a fila com ponteiros para o início e o final
typedef struct {
    No *inicio;
    No *fim;
} Fila;

// Função para inicializar a fila
void inicializarFila(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

// Função para liberar a memória da fila
void liberarFila(Fila *fila) {
    No *atual = fila->inicio;
    while (atual != NULL) {
        No *temp = atual;
        atual = atual->prox;
        free(temp);
    }
    fila->inicio = NULL;
    fila->fim = NULL;
}

// Função para adicionar um elemento na fila
int enfileirar(Fila *fila, UsuarioLance dados) {
    No *novoNo = (No *)malloc(sizeof(No));
    if (novoNo == NULL) {
        return 0;  // Falha ao alocar memória
    }
    novoNo->dados = dados;
    novoNo->prox = NULL;

    if (fila->fim == NULL) {
        // Fila está vazia
        fila->inicio = novoNo;
    } else {
        // Adiciona ao final da fila
        fila->fim->prox = novoNo;
    }
    fila->fim = novoNo;
    return 1;  // Sucesso
}

// Função para remover um elemento da fila
int desenfileirar(Fila *fila, UsuarioLance *dadosRemovidos) {
    if (fila->inicio == NULL) {
        return 0;  // Fila vazia
    }
    No *temp = fila->inicio;
    *dadosRemovidos = temp->dados;
    fila->inicio = fila->inicio->prox;

    // Se a fila ficou vazia, ajusta o ponteiro de fim
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(temp);
    return 1;
}
