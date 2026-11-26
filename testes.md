# Roteiro de testes - PDV Mercadinho

## Objetivo

Verificar o funcionamento das funcionalidades do sistema e o tratamento de entradas inválidas.

## Dados utilizados

| Código | Produto | Preço | Estoque inicial |
|---|---|---|---|
| 101 | Arroz | R$ 6,50 | 20 |
| 102 | Feijão | R$ 8,00 | 3 |
| 103 | Leite | R$ 5,00 | 10 |

## Casos de teste

| ID | Teste | Procedimento | Resultado esperado |
|---|---|---|---|
| 01 | Cadastro | Cadastrar os três produtos da tabela. | Produtos cadastrados com sucesso. |
| 02 | Código duplicado | Tentar cadastrar outro produto com código 101. | O sistema rejeita o código repetido. |
| 03 | Preço inválido | Informar um preço negativo durante o cadastro. | O sistema solicita um novo valor. |
| 04 | Entrada em estoque | Adicionar 10 unidades ao produto 101. | Estoque atualizado para 30 unidades. |
| 05 | Listagem | Selecionar a opção 3 do menu. | Todos os produtos são exibidos, com alerta de estoque baixo para o feijão. |
| 06 | Consulta | Consultar o produto de código 103. | Os dados do leite são exibidos. |
| 07 | Código inexistente | Consultar o código 999. | Mensagem de produto não encontrado. |
| 08 | Estoque insuficiente | Tentar comprar 5 unidades de feijão. | O sistema rejeita a quantidade. |
| 09 | Venda com vários itens | Comprar 2 unidades de arroz e 1 de feijão. | Total da compra de R$ 21,00. |
| 10 | Pagamento insuficiente | Informar R$ 15,00 na venda anterior. | O sistema solicita um novo pagamento. |
| 11 | Pagamento e troco | Informar R$ 30,00 para concluir a venda. | Troco de R$ 9,00 e baixa no estoque. |
| 12 | Relatório do dia | Selecionar a opção 6 após concluir a venda. | 1 venda, R$ 21,00 arrecadados e arroz como produto mais vendido. |

## Observações

Os testes devem ser executados em sequência, sem encerrar o programa, pois os dados são armazenados apenas em memória.

Nos testes de cadastro inválido, utilizar o fim da entrada para encerrar a execução em uma sessão separada ou corrigir os dados antes de continuar. Para os resultados da tabela, considerar apenas os três produtos iniciais.

Após a conclusão da venda, o estoque esperado é de 28 unidades de arroz, 2 unidades de feijão e 10 unidades de leite.

## Resultados dos testes

- 01 — Cadastro: Aprovado
- 02 — Código duplicado: Aprovado
- 03 — Preço negativo: Aprovado
- 04 — Entrada em estoque: Aprovado
- 05 — Listagem: Aprovado
- 06 — Consulta: Aprovado
- 07 — Código inexistente: Aprovado
- 08 — Estoque insuficiente: Aprovado
- 09 — Venda com vários itens: Aprovado
- 10 — Pagamento insuficiente: Aprovado
- 11 — Pagamento correto: Aprovado
- 12 — Relatório: Aprovado

Testes aprovados: 12/12