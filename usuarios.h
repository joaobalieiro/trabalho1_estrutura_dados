#ifndef USUARIO_H
#define USUARIO_H

// Estrutura para armazenar informações do usuário e dos lances
typedef struct {
    char nome[50];
    float lance;
} UsuarioLance;

// Estrutura do nó para armazenar o dado e o ponteiro para o próximo nó
typedef struct NoUsuario {
    UsuarioLance dados;
    struct NoUsuario *prox;
} NoUsuario;

// Estrutura para a fila com ponteiros para o início e o final
typedef struct {
    NoUsuario *inicio;
    NoUsuario *fim;
} Fila;

// Função para inicializar a fila
void inicializarFila(Fila *fila);

// Função para liberar a memória da fila
void liberarFila(Fila *fila);

// Função para adicionar um elemento na fila
int enfileirar(Fila *fila, UsuarioLance dados);

// Função para remover um elemento da fila
int desenfileirar(Fila *fila, UsuarioLance *dadosRemovidos);

#endif

