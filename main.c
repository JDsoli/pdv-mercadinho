#include <stdio.h>
#include <math.h>
#include <limits.h>


#define MAX_PRODUTOS 50

typedef struct {
    int codigo;
    char nome[31];
    double preco;
    int quantidade;
    int vendidos;
} Produto;

Produto produtos[MAX_PRODUTOS];
int totalProdutos = 0;

void limparEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lerInteiro() {
    int valor;

    while (scanf("%d", &valor) != 1) {
        if (feof(stdin)) {
            return -1;
        }

        limparEntrada();
        printf("Valor invalido! Digite novamente: ");
    }

    limparEntrada();
    return valor;
}

double lerDecimal() {
    double valor;

    while (scanf("%lf", &valor) != 1) {
        if (feof(stdin)) {
            return -1;
        }

        limparEntrada();
        printf("Valor invalido! Digite novamente: ");
    }

    limparEntrada();
    return valor;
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

    printf("Nome: ");
    if (scanf(" %30[^\n]", novo.nome) != 1) {
        limparEntrada();
        return;
    }
    limparEntrada();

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

void listarEstoque() {
    printf("\n===== LISTAGEM DE ESTOQUE =====\n");

    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado!\n");
        return;
    }

    for (int i = 0; i < totalProdutos; i++) {
        printf("\nCodigo: %d\n", produtos[i].codigo);
        printf("Nome: %s\n", produtos[i].nome);
        printf("Preco: R$ %.2f\n", produtos[i].preco);
        printf("Quantidade: %d\n", produtos[i].quantidade);

        if (produtos[i].quantidade < 5) {
            printf("ALERTA: Estoque baixo!\n");
        }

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

    printf("\nCodigo: %d\n", produtos[posicao].codigo);
    printf("Nome: %s\n", produtos[posicao].nome);
    printf("Preco: R$ %.2f\n", produtos[posicao].preco);
    printf("Quantidade: %d\n", produtos[posicao].quantidade);

    if (produtos[posicao].quantidade < 5) {
        printf("ALERTA: Estoque baixo!\n");
    }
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

        if (scanf("%d", &opcao) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            if (c == EOF) {
                return 0;
            }
            printf("Entrada invalida!\n");
            opcao = 0;
            continue;
        }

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
                printf("Realizar venda\n");
                break;
            case 6:
                printf("Relatorio do dia\n");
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