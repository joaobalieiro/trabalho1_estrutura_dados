// João Pedro Pereira Balieiro 12676615

#include <stdio.h>
#include "produtos.h"
#include <stdlib.h>

// Função que recebe informações do no de um produto e printa as informações nele
void processar_produto(NoProduto *produto) {
    printf("Produto: %s\n", produto->nome);

    // Exibi todos os lances da pilha para esse produto
    NoPilhaLance *atualLance = produto->lances->topo;
    while (atualLance != NULL) {
        printf("  Lance: R$%.2f por %s\n", atualLance->lance->valor, atualLance->lance->usuario);
        atualLance = atualLance->prox;
    }
}

// Função geral do leilao
void leilao(ListaProdutos *listaProdutos) {
    int opcao = 0;
    char nome[50], nome_usuario[50];
    float valor;

    while (opcao != 5) {
        printf("\nCaro usuario, suas opcoes sao:\n");
        printf("1) Cadastrar um produto\n");
        printf("2) Listar produtos e lances\n");
        printf("3) Dar um lance\n");
        printf("4) Listar outros produtos para lances\n");
        printf("5) Encerrar leilao\n");
        printf("O que deseja fazer?\n");
        printf("Resposta, digite o numero inteiro da opcao: ");
        scanf("%d", &opcao);

        // Verifica se a opção está dentro do intervalo esperado
        if (opcao < 1 || opcao > 5) {
            printf("Opcao invalida. Por favor, escolha uma opcao entre 1 e 5.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                // Cadastra um produto
                printf("Entre com o nome do produto: ");
                scanf("%s", nome);
                if (adicionarProduto(listaProdutos, nome))
                    printf("Produto cadastrado com sucesso!\n");
                else
                    printf("Erro ao cadastrar o produto.\n");
                break;

            case 2:
                // Lista produtos e lances
                enviarElementosLista(listaProdutos, processar_produto);
                break;

            case 3:
                // Da um lance
                printf("Entre com seu nome: ");
                scanf("%s", nome_usuario);
                printf("Entre com o valor do lance: R$ ");
                scanf("%f", &valor);
                printf("Entre com o nome do produto: ");
                scanf("%s", nome);

                if (adicionarLance(listaProdutos, nome, nome_usuario, valor))
                    printf("Lance dado com sucesso!\n");
                else
                    printf("Seu lance nao foi aceito.\n");
                break;

            case 4:
                // Lista outros produtos para lances
                printf("Sugestao de produtos:\n");
                ListaSugestoes *sugestoes = sugerir_produtos_para_usuarios(listaProdutos);

                // Processa e printar as sugestões
                NoSugestao *atualSugestao = sugestoes->inicio;
                while (atualSugestao != NULL) {
                    printf("Sugestao para %s: Considere dar um novo lance para o produto '%s'\n",
                           atualSugestao->dados.usuario, atualSugestao->dados.produto);
                    atualSugestao = atualSugestao->prox;
                }

                // Libera a lista de sugestões
                liberar_lista_sugestoes(sugestoes);
                break;

            case 5:
                // Lista vencedores
                printf("Listando vencedores:\n");
                ListaVencedores *vencedores = listar_vencedores(listaProdutos);

                // Processa e printa os vencedores
                NoVencedor *atualVencedor = vencedores->inicio;
                while (atualVencedor != NULL) {
                    printf("Produto: %s - Vencedor: %s com lance de R$%.2f\n",
                           atualVencedor->dados.produto, atualVencedor->dados.usuario, atualVencedor->dados.valor);
                    atualVencedor = atualVencedor->prox;
                }

                // Libera a lista de vencedores
                liberar_lista_vencedores(vencedores);
                break;
        }
    }
}

int main() {
    int continuar = 1;

    while (continuar == 1) {
        // Inicializa a lista de produtos
        ListaProdutos listaProdutos;
        inicializarListaProdutos(&listaProdutos);

        // Chama o leilao para interações do usuário
        leilao(&listaProdutos);

        // Libera a memória alocada para a lista de produtos ao final
        liberarListaProdutos(&listaProdutos);

        printf("Para fazer um novo leilao digite 1, para encerrar digite 0\n");
        scanf("%d", &continuar);
        system("cls");
    }

    return 0;
}


