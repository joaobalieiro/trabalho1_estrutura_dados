#ifndef PRODUTO_H
#define PRODUTO_H

#include "lance.h"
#include "usuarios.h"

// Estrutura para o nó do produto
typedef struct NoProduto {
    char nome[50];
    PilhaLances *lances;  // Pilha de lances do produto
    Fila *usuarios;       // Fila de usuários que deram lances
    struct NoProduto *prox; // Próximo produto na lista
} NoProduto;

// Estrutura para a lista ordenada de produtos
typedef struct {
    NoProduto *inicio;
} ListaProdutos;

// Estrutura para armazenar o vencedor de cada produto
typedef struct {
    char produto[50];
    char usuario[50];
    float valor;
} Vencedor;

// Estrutura para armazenar uma lista de vencedores
typedef struct NoVencedor {
    Vencedor dados;
    struct NoVencedor *prox;
} NoVencedor;

typedef struct {
    NoVencedor *inicio;
} ListaVencedores;

// Estrutura para armazenar a sugestão de produtos
typedef struct {
    char usuario[50];
    char produto[50];
} Sugestao;

// Estrutura para armazenar uma lista de sugestões
typedef struct NoSugestao {
    Sugestao dados;
    struct NoSugestao *prox;
} NoSugestao;

typedef struct {
    NoSugestao *inicio;
} ListaSugestoes;

// Função para inicializar a lista de produtos
void inicializarListaProdutos(ListaProdutos *lista);

// Função para liberar a memória da lista de produtos
void liberarListaProdutos(ListaProdutos *lista);

// Função para adicionar produto na lista em ordem alfabética
int adicionarProduto(ListaProdutos *lista, const char *nome);

// Função para adicionar lance a um produto específico
int adicionarLance(ListaProdutos *lista, const char *nomeProduto, const char *usuario, float valor);

// Função para enviar elementos da lista em ordem alfabética
void enviarElementosLista(ListaProdutos *lista, void (*processar_produto)(NoProduto *));

// Função para inicializar a lista de vencedores
ListaVencedores* criar_lista_vencedores();

// Função para adicionar um vencedor a um produto específico
void adicionar_vencedor(ListaVencedores *lista, const char *produto, const char *usuario, float valor);

// Função para mostrar o vencedor de produto específico
ListaVencedores* listar_vencedores(ListaProdutos *lista);

void liberar_lista_vencedores(ListaVencedores *lista);

// Função para inicializar a lista de sugestões
ListaSugestoes* criar_lista_sugestoes();

// Função para adicionar uma sugestão
void adicionar_sugestao(ListaSugestoes *lista, const char *usuario, const char *produto);

// Função para mostrar as sugestões para cada usuario
ListaSugestoes* sugerir_produtos_para_usuarios(ListaProdutos *lista);

void liberar_lista_sugestoes(ListaSugestoes *lista);

#endif
