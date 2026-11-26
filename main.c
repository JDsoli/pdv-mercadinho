#include <stdio.h>
#include <math.h>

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
                printf("Entrada em estoque\n");
                break;
            case 3:
                printf("Listagem de estoque\n");
                break;
            case 4:
                printf("Consulta de produto\n");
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