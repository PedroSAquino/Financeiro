# Financeiro

Aplicativo de finanças pessoais, feito para praticar o conteúdo de Programação 1 e 2 (C++). A ideia é ter um núcleo de regras em C++ e, nas próximas versões, uma interface web ligada a ele.

## Tecnologias

- **C++17**: classes, herança, polimorfismo, ponteiros inteligentes, contêineres da biblioteca padrão e exceções
- **HTML, CSS e JavaScript**: interface web (planejada)
- **WebAssembly (Emscripten)**: ponte entre o C++ e o navegador (planejado)

Os valores em dinheiro são guardados em **centavos**, como `long long`, para evitar erros de arredondamento com números decimais.

## Diagrama de classes

![Diagrama de classes](docs/diagrama-classes.png)

## O que já funciona

Menu de console com:

1. Adicionar receita
2. Adicionar despesa
3. Listar todos os lançamentos
4. Remover um lançamento pelo id
5. Resumo de um mês: receitas, despesas, resultado do mês, acumulado, saldo atual e gastos por categoria
6. Buscar lançamentos por descrição ou categoria
7. Listar os lançamentos de um mês
8. Editar um lançamento
9. Exportar os lançamentos para CSV (abre no Excel)
10. Fazer backup dos dados em um arquivo `.bak`
11. Restaurar um backup (se o arquivo estiver quebrado, nada é alterado)

Os dados são salvos automaticamente em `dados.txt` e carregados ao abrir o programa. Se o arquivo estiver corrompido, o programa avisa e não o sobrescreve.

O arquivo `dados.txt` fica só no seu computador e não é enviado ao GitHub.

## Estrutura do projeto

```
include/   cabeçalhos (.hpp)
src/       implementação (.cpp) e main
tests/     programas de teste
docs/      diagramas e documentação
```

## Roteiro

- [x] Versão 1a: núcleo em C++ com menu de console e dados salvos em arquivo
- [ ] Versão 1b: interface web com gráficos mensal e acumulado
- [x] Versão 2: busca, filtro por mês, gastos por categoria e edição
- [x] Versão 3: backup e exportação em CSV
- [ ] Versão 4: lançamentos recorrentes e parcelas
- [ ] Versão 5: metas e objetivo de economia
- [ ] Versão 6: tema escuro e uso offline
- [ ] Versão 7: investimentos e simulador de juros
- [ ] Versão 8: câmbio, Selic e inflação via APIs

## Como executar

Requisitos: compilador C++ com suporte a C++17 (g++).

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o financeiro
./financeiro
```

No Windows (PowerShell), use `.\financeiro`. Se os acentos aparecerem errados no terminal, rode `chcp 65001` antes.

Formatos aceitos nas entradas do menu:

- Valor: `180,50`, `180.5` ou `180`
- Data: `DD/MM/AAAA`
- Mês: `MM/AAAA`

Descrição e categoria não podem conter o caractere `;`, que é usado como separador no arquivo de dados.

Arquivos de backup terminam em `.bak` e arquivos exportados em `.csv`. Nenhum deles é enviado ao GitHub.

## Autor

Pedro Silva de Aquino  
[github.com/PedroSAquino](https://github.com/PedroSAquino)