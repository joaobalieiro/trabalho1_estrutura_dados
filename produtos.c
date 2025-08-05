// João Pedro Pereira Balieiro 12676615

#include <stdlib.h>
#include <string.h>

#include "lance.h"
#include "usuarios.h"

// Estrutura para o nó do produto
typedef struct NoProduto {
    char nome[50];
    PilhaLances *lances;
    Fila *usuarios;
    struct NoProduto *prox;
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
void inicializarListaProdutos(ListaProdutos *lista) {
    lista->inicio = NULL;
}

// Função para liberar a memória da lista de produtos
void liberarListaProdutos(ListaProdutos *lista) {
    NoProduto *atual = lista->inicio;
    while (atual != NULL) {
        NoProduto *temp = atual;
        atual = atual->prox;
        liberar_pilha_lances(temp->lances);
        liberarFila(temp->usuarios);
        free(temp);
    }
    lista->inicio = NULL;
}

// Função para criar um novo nó de produto
NoProduto* criarNoProduto(const char *nome) {
    NoProduto *novoProduto = (NoProduto *)malloc(sizeof(NoProduto));
    if (novoProduto) {
        strncpy(novoProduto->nome, nome, 50);
        novoProduto->lances = criar_pilha_lances();
        novoProduto->usuarios = (Fila *)malloc(sizeof(Fila));
        inicializarFila(novoProduto->usuarios);
        novoProduto->prox = NULL;
    }
    return novoProduto;
}

// Função para adicionar produto na lista em ordem alfabética
int adicionarProduto(ListaProdutos *lista, const char *nome) {
    NoProduto *novoProduto = criarNoProduto(nome);
    if (!novoProduto) return 0;

    NoProduto *atual = lista->inicio;
    NoProduto *anterior = NULL;

    while (atual != NULL && strcmp(atual->nome, nome) < 0) {
        anterior = atual;
        atual = atual->prox;
    }

    if (anterior == NULL) {
        novoProduto->prox = lista->inicio;
        lista->inicio = novoProduto;
    } else {
        novoProduto->prox = anterior->prox;
        anterior->prox = novoProduto;
    }

    return 1;
}

// Função para adicionar lance a um produto específico
int adicionarLance(ListaProdutos *lista, const char *nomeProduto, const char *usuario, float valor) {
    NoProduto *atual = lista->inicio;

    while (atual != NULL && strcmp(atual->nome, nomeProduto) != 0) {
        atual = atual->prox;
    }

    if (!atual) return 0;

    if (atual->lances->topo && valor < atual->lances->topo->lance->valor) {
        return 0;
    }

    Lance *novoLance = criar_lance(usuario, valor);
    if (!empilhar_lance(atual->lances, novoLance)) return 0;

    UsuarioLance dadosUsuario;
    strncpy(dadosUsuario.nome, usuario, 50);
    dadosUsuario.lance = valor;
    enfileirar(atual->usuarios, dadosUsuario);

    return 1;
}

// Função para enviar cada produto da lista para o main, onde será feita a impressão
void enviarElementosLista(ListaProdutos *lista, void (*processar_produto)(NoProduto *)) {
    NoProduto *atual = lista->inicio;
    while (atual != NULL) {
        processar_produto(atual);
        atual = atual->prox;
    }
}

// Função para inicializar a lista de vencedores
ListaVencedores* criar_lista_vencedores() {
    ListaVencedores *lista = (ListaVencedores *)malloc(sizeof(ListaVencedores));
    if (lista) {
        lista->inicio = NULL;
    }
    return lista;
}

// Função para adicionar um vencedor à lista
void adicionar_vencedor(ListaVencedores *lista, const char *produto, const char *usuario, float valor) {
    NoVencedor *novo = (NoVencedor *)malloc(sizeof(NoVencedor));
    if (novo) {
        strncpy(novo->dados.produto, produto, sizeof(novo->dados.produto));
        strncpy(novo->dados.usuario, usuario, sizeof(novo->dados.usuario));
        novo->dados.valor = valor;
        novo->prox = lista->inicio;
        lista->inicio = novo;
    }
}

// Função para listar os vencedores
ListaVencedores* listar_vencedores(ListaProdutos *lista) {
    ListaVencedores *vencedores = criar_lista_vencedores();
    if (lista == NULL || lista->inicio == NULL) {
        return vencedores;
    }

    NoProduto *atual = lista->inicio;
    while (atual != NULL) {
        // Verificar o lance vencedor no topo da pilha de lances
        if (atual->lances->topo != NULL) {
            Lance *lance_vencedor = atual->lances->topo->lance;
            adicionar_vencedor(vencedores, atual->nome, lance_vencedor->usuario, lance_vencedor->valor);
        }
        atual = atual->prox;
    }
    return vencedores;
}

// Função para liberar memória da lista de vencedores
void liberar_lista_vencedores(ListaVencedores *lista) {
    NoVencedor *atual = lista->inicio;
    while (atual != NULL) {
        NoVencedor *temp = atual;
        atual = atual->prox;
        free(temp);
    }
    free(lista);
}

// Função para inicializar a lista de sugestões
ListaSugestoes* criar_lista_sugestoes() {
    ListaSugestoes *lista = (ListaSugestoes *)malloc(sizeof(ListaSugestoes));
    if (lista) {
        lista->inicio = NULL;
    }
    return lista;
}

// Função para adicionar uma sugestão à lista
void adicionar_sugestao(ListaSugestoes *lista, const char *usuario, const char *produto) {
    NoSugestao *novo = (NoSugestao *)malloc(sizeof(NoSugestao));
    if (novo) {
        strncpy(novo->dados.usuario, usuario, sizeof(novo->dados.usuario));
        strncpy(novo->dados.produto, produto, sizeof(novo->dados.produto));
        novo->prox = lista->inicio;
        lista->inicio = novo;
    }
}

// Função para sugerir produtos para usuários
ListaSugestoes* sugerir_produtos_para_usuarios(ListaProdutos *lista) {
    ListaSugestoes *sugestoes = criar_lista_sugestoes();
    NoProduto *produto_atual = lista->inicio;

    // Percorre todos os produtos
    while (produto_atual != NULL) {
        PilhaLances *pilhaLances = produto_atual->lances;

        if (pilhaLances->topo != NULL) {
            Lance *maiorLance = pilhaLances->topo->lance;
            NoPilhaLance *noAtual = pilhaLances->topo->prox;

            // Percorre a pilha de lances para encontrar o maior lance e seus usuários
            while (noAtual != NULL) {
                Lance *lance = noAtual->lance;

                // Aqui estamos verificando o usuário que perdeu
                // Agora precisamos verificar se o usuário já deu um lance em outros produtos
                NoProduto *produtosVerificados = lista->inicio;
                int jaDeuLance = 0;

                while (produtosVerificados != NULL) {
                    if (strcmp(produtosVerificados->nome, produto_atual->nome) != 0) {
                        PilhaLances *pilhaVerificada = produtosVerificados->lances;
                        NoPilhaLance *lanceAtual = pilhaVerificada->topo;

                        // Verifica se o usuário já deu lance neste produto
                        while (lanceAtual != NULL) {
                            if (strcmp(lanceAtual->lance->usuario, lance->usuario) == 0) {
                                jaDeuLance = 1;
                                break;
                            }
                            lanceAtual = lanceAtual->prox;
                        }
                    }
                    produtosVerificados = produtosVerificados->prox;
                }

                // Sugere o produto se o usuário não tiver dado um lance
                if (!jaDeuLance) {
                    adicionar_sugestao(sugestoes, lance->usuario, produto_atual->nome);
                }

                noAtual = noAtual->prox;
            }
        }

        produto_atual = produto_atual->prox;
    }

    return sugestoes;
}

// Função para liberar memória da lista de sugestões
void liberar_lista_sugestoes(ListaSugestoes *lista) {
    NoSugestao *atual = lista->inicio;
    while (atual != NULL) {
        NoSugestao *temp = atual;
        atual = atual->prox;
        free(temp);
    }
    free(lista);
}






