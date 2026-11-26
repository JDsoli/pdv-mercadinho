#include <stdio.h>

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
                printf("Cadastro de produto\n");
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