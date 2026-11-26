# PDV Mercadinho

Sistema de ponto de venda para um mercadinho, desenvolvido em linguagem C para a disciplina de Programação Imperativa e Funcional (PIF) da CESAR School.

## Funcionalidades

- Cadastro de produtos.
- Entrada e controle de estoque.
- Listagem e consulta de produtos.
- Alerta de estoque abaixo de 5 unidades.
- Venda com varios itens.
- Calculo de subtotal, total e troco.
- Relatorio de vendas do dia.
- Validacao de entradas.

## Requisitos

- Compilador GCC.
- Linguagem C (C11).
- Terminal.

## Como compilar

No Windows:

```bash
gcc main.c -o pdv.exe -std=c11 -Wall -Wextra -lm
```

## Como executar

No PowerShell:

```powershell
.\pdv.exe
```

No Linux:

```bash
gcc main.c -o pdv -std=c11 -Wall -Wextra -lm
./pdv
```

## Estrutura do projeto

- main.c: codigo-fonte do sistema.
- testes.md: roteiro de testes.
- relatorio.pdf: relatorio do projeto.
- README.md: documentacao.
- .gitignore: arquivos ignorados pelo Git.

## Detalhes da implementacao

O sistema suporta ate 50 produtos cadastrados e 20 produtos diferentes por venda. Os dados sao armazenados em vetores de structs e permanecem apenas na memoria durante a execucao.

Foram utilizadas funcoes, estruturas condicionais, lacos de repeticao, vetores, structs e ponteiros.

## Autor

Jardel Simplicio de Oliveira Junior

ADS - CESAR School | PIF - 2026.2

Projeto desenvolvido individualmente.
