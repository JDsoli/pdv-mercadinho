#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define MAX_PRODUTOS 50
#define MAX_ITENS 20

typedef struct {
    int codigo;
    char nome[31];
    double preco;
    int quantidade;
    long long vendidos;
} Produto;

typedef struct {
    int posicaoProduto;
    int quantidade;
    double subtotal;
} ItemVenda;

Produto produtos[MAX_PRODUTOS];
int totalProdutos = 0;
int totalVendas = 0;
double totalArrecadado = 0.0;

void limparEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerInteiro() {
    char entrada[100];
    char *fim;
    long valor;

    while (1) {
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            exit(0);
        }

        if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
            limparEntrada();
            printf("Entrada muito longa! Digite novamente: ");
            continue;
        }

        errno = 0;
        valor = strtol(entrada, &fim, 10);

        if (fim != entrada) {
            while (isspace((unsigned char)*fim)) {
                fim++;
            }

            if (*fim == '\0' && errno == 0 &&
                valor >= INT_MIN && valor <= INT_MAX) {
                return (int)valor;
            }
        }

        printf("Valor invalido! Digite novamente: ");
    }
}

double lerDecimal() {
    char entrada[100];
    char *fim;
    double valor;

    while (1) {
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            exit(0);
        }

        if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
            limparEntrada();
            printf("Entrada muito longa! Digite novamente: ");
            continue;
        }

        for (int i = 0; entrada[i] != '\0'; i++) {
            if (entrada[i] == ',') {
                entrada[i] = '.';
            }
        }

        errno = 0;
        valor = strtod(entrada, &fim);

        if (fim != entrada) {
            while (isspace((unsigned char)*fim)) {
                fim++;
            }

            if (*fim == '\0' && errno == 0 &&
                isfinite(valor) &&
                fabs(valor) <= 1000000000.0) {
                return round(valor * 100.0) / 100.0;
            }
        }

        printf("Valor invalido! Digite novamente: ");
    }
}

int buscarProduto(int codigo) {
    for (int i = 0; i < totalProdutos; i++) {
        if (produtos[i].codigo == codigo) {
            return i;
        }
    }

    return -1;
}

void cadastrarProduto() {
    Produto novo;

    if (totalProdutos >= MAX_PRODUTOS) {
        printf("Limite de produtos atingido!\n");
        return;
    }

    printf("\n===== CADASTRO DE PRODUTO =====\n");

    printf("Codigo: ");
    novo.codigo = lerInteiro();

    while (novo.codigo <= 0 ||
           buscarProduto(novo.codigo) != -1) {

        if (feof(stdin)) return;

        printf("Codigo invalido ou ja cadastrado!\n");
        printf("Digite outro codigo: ");
        novo.codigo = lerInteiro();
    }

    char nomeDigitado[100];

    while (1) {
    printf("Nome: ");

    if (fgets(nomeDigitado, sizeof(nomeDigitado), stdin) == NULL) {
        return;
    }

    if (strchr(nomeDigitado, '\n') == NULL && !feof(stdin)) {
        limparEntrada();
        printf("Nome muito longo!\n");
        continue;
    }

    nomeDigitado[strcspn(nomeDigitado, "\n")] = '\0';

    if (strlen(nomeDigitado) > 30 ||
        strspn(nomeDigitado, " \t\r") == strlen(nomeDigitado)) {
        printf("Nome invalido! Use de 1 a 30 caracteres.\n");
        continue;
    }

    strcpy(novo.nome, nomeDigitado);
    break;
}
    do {
        printf("Preco: R$ ");
        novo.preco = lerDecimal();

        if (feof(stdin)) return;

        if (!isfinite(novo.preco) || novo.preco < 0) {
            printf("Preco invalido!\n");
        }

    } while (!isfinite(novo.preco) || novo.preco < 0);

    do {
        printf("Quantidade inicial: ");
        novo.quantidade = lerInteiro();

        if (feof(stdin)) return;

        if (novo.quantidade < 0) {
            printf("Quantidade invalida!\n");
        }

    } while (novo.quantidade < 0);

    novo.vendidos = 0;

    produtos[totalProdutos] = novo;
    totalProdutos++;

    printf("Produto cadastrado com sucesso!\n");
}

void entradaEstoque() {
    int codigo, quantidade, posicao;

    printf("\n===== ENTRADA EM ESTOQUE =====\n");

    printf("Codigo do produto: ");
    codigo = lerInteiro();

    posicao = buscarProduto(codigo);

    if (posicao == -1) {
        printf("Produto nao encontrado!\n");
        return;
    }

    printf("Produto: %s\n", produtos[posicao].nome);
    printf("Estoque atual: %d\n", produtos[posicao].quantidade);

    do {
        printf("Quantidade recebida: ");
        quantidade = lerInteiro();

        if (feof(stdin)) return;

        if (quantidade <= 0 ||
            quantidade > INT_MAX - produtos[posicao].quantidade) {
            printf("Quantidade invalida!\n");
        }

    } while (quantidade <= 0 ||
             quantidade > INT_MAX - produtos[posicao].quantidade);

    produtos[posicao].quantidade += quantidade;

    printf("Estoque atualizado com sucesso!\n");
    printf("Novo estoque: %d\n", produtos[posicao].quantidade);
}

void exibirProduto(const Produto *produto) {
    printf("\nCodigo: %d\n", produto->codigo);
    printf("Nome: %s\n", produto->nome);
    printf("Preco: R$ %.2f\n", produto->preco);
    printf("Quantidade: %d\n", produto->quantidade);

    if (produto->quantidade < 5) {
        printf("ALERTA: Estoque baixo!\n");
    }
}

void listarEstoque() {
    printf("\n===== LISTAGEM DE ESTOQUE =====\n");

    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    for (int i = 0; i < totalProdutos; i++) {
        exibirProduto(&produtos[i]);
        printf("------------------------------\n");
    }

    printf("Total de produtos cadastrados: %d\n", totalProdutos);
}

void consultarProduto() {
    int codigo, posicao;

    printf("\n===== CONSULTA DE PRODUTO =====\n");

    printf("Codigo do produto: ");
    codigo = lerInteiro();

    posicao = buscarProduto(codigo);

    if (posicao == -1) {
        printf("Produto nao encontrado!\n");
        return;
    }

    exibirProduto(&produtos[posicao]);
}

int buscarItemCarrinho(ItemVenda carrinho[],
                      int totalItens, int posicao) {

    for (int i = 0; i < totalItens; i++) {
        if (carrinho[i].posicaoProduto == posicao) {
            return i;
        }
    }

    return -1;
}

void realizarVenda() {
    ItemVenda carrinho[MAX_ITENS];

    int totalItens = 0;
    int codigo, quantidade, posicao;
    int indice, quantidadeCarrinho;
    double total = 0.0;
    double pagamento, troco;

    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    printf("\n===== NOVA VENDA =====\n");

    while (1) {
        printf("\nCodigo do produto (0 para finalizar): ");
        codigo = lerInteiro();

        if (feof(stdin)) return;

        if (codigo == 0) {
            break;
        }

        posicao = buscarProduto(codigo);

        if (posicao == -1) {
            printf("Produto nao encontrado!\n");
            continue;
        }

        indice = buscarItemCarrinho(carrinho,
                                    totalItens, posicao);

        if (indice == -1 && totalItens >= MAX_ITENS) {
            printf("Carrinho cheio!\n");
            continue;
        }

        quantidadeCarrinho = 0;

        if (indice != -1) {
            quantidadeCarrinho = carrinho[indice].quantidade;
        }

        printf("Produto: %s\n", produtos[posicao].nome);
        printf("Preco: R$ %.2f\n", produtos[posicao].preco);
        printf("Quantidade disponivel: %d\n",
               produtos[posicao].quantidade - quantidadeCarrinho);

        printf("Quantidade desejada: ");
        quantidade = lerInteiro();

        if (feof(stdin)) return;

        if (quantidade <= 0) {
            printf("Quantidade invalida!\n");
            continue;
        }

        if (quantidade >
            produtos[posicao].quantidade - quantidadeCarrinho) {

            printf("Estoque insuficiente!\n");
            continue;
        }

        if (indice == -1) {
            indice = totalItens;

            carrinho[indice].posicaoProduto = posicao;
            carrinho[indice].quantidade = 0;

            totalItens++;
        }

        carrinho[indice].quantidade += quantidade;

        carrinho[indice].subtotal =
            carrinho[indice].quantidade *
            produtos[posicao].preco;

        printf("Produto adicionado ao carrinho!\n");
        printf("Subtotal: R$ %.2f\n",
               carrinho[indice].subtotal);
    }

    if (totalItens == 0) {
        printf("Venda cancelada. Carrinho vazio!\n");
        return;
    }

    printf("\n===== RESUMO DA COMPRA =====\n");

    for (int i = 0; i < totalItens; i++) {
        posicao = carrinho[i].posicaoProduto;

        printf("%s - %d un. - R$ %.2f\n",
               produtos[posicao].nome,
               carrinho[i].quantidade,
               carrinho[i].subtotal);

        total += carrinho[i].subtotal;
    }

    total = round(total * 100.0) / 100.0;

    printf("------------------------------\n");
    printf("Total da compra: R$ %.2f\n", total);

    do {
        printf("Valor pago: R$ ");
        pagamento = lerDecimal();

        if (feof(stdin)) return;

        if (!isfinite(pagamento) || pagamento < total) {
            printf("Valor pago invalido ou insuficiente!\n");
        }

    } while (!isfinite(pagamento) || pagamento < total);

    troco = pagamento - total;

    for (int i = 0; i < totalItens; i++) {
        posicao = carrinho[i].posicaoProduto;

        Produto *produto = &produtos[posicao];
        produto->quantidade -= carrinho[i].quantidade;
        produto->vendidos += carrinho[i].quantidade;
    }

    totalVendas++;
    totalArrecadado += total;

    printf("\nTroco: R$ %.2f\n", troco);
    printf("Venda realizada com sucesso!\n");
}

void relatorioDia() {
    int maisVendido = -1;
    long long totalUnidades = 0;

    printf("\n===== RELATORIO DO DIA =====\n");

    printf("Vendas realizadas: %d\n", totalVendas);
    printf("Total arrecadado: R$ %.2f\n", totalArrecadado);

    if (totalVendas == 0) {
        printf("Nenhuma venda realizada!\n");
        return;
    }

    for (int i = 0; i < totalProdutos; i++) {
        totalUnidades += produtos[i].vendidos;

        if (produtos[i].vendidos > 0) {
            if (maisVendido == -1 ||
                produtos[i].vendidos >
                produtos[maisVendido].vendidos) {

                maisVendido = i;
            }
        }
    }

    printf("Total de unidades vendidas: %lld\n", totalUnidades);

    if (maisVendido != -1) {
        printf("\nProduto mais vendido:\n");
        printf("Codigo: %d\n", produtos[maisVendido].codigo);
        printf("Nome: %s\n", produtos[maisVendido].nome);
        printf("Unidades vendidas: %lld\n",produtos[maisVendido].vendidos);
    }

    printf("============================\n");
}

void exibirMenu() {
    printf("\n===== PDV MERCADINHO =====\n");
    printf("1 - Cadastrar produto\n");
    printf("2 - Entrada em estoque\n");
    printf("3 - Listar estoque\n");
    printf("4 - Consultar produto\n");
    printf("5 - Realizar venda\n");
    printf("6 - Relatorio do dia\n");
    printf("7 - Sair\n");
    printf("Escolha uma opcao: ");
}

int main() {
    int opcao;

    do {
        exibirMenu();

        opcao = lerInteiro();

        switch (opcao) {
            case 1:
                cadastrarProduto();
                break;
            case 2:
                entradaEstoque();
                break;
            case 3:
                listarEstoque();
                break;
            case 4:
                consultarProduto();
                break;
            case 5:
                realizarVenda();
                break;
            case 6:
                relatorioDia();
                break;
            case 7:
                printf("Encerrando sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 7);

    return 0;
}