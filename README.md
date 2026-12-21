# Financeiro

Aplicativo de finanças pessoais, feito para praticar o conteúdo de Programação 1 e 2 (C++). A ideia é ter um núcleo de regras em C++ e, nas próximas versões, uma interface web ligada a ele.

## Tecnologias

- **C++17**: classes, herança, polimorfismo, ponteiros inteligentes e exceções
- **HTML, CSS e JavaScript**: interface web (planejada)
- **WebAssembly (Emscripten)**: ponte entre o C++ e o navegador (planejado)

Os valores em dinheiro são guardados em **centavos**, como `long long`, para evitar erros de arredondamento com números decimais.

## Diagrama de classes

![Diagrama de classes](docs/diagrama-classes.png)

*Versão 1a*

markdown
## O que já funciona

Menu de console com:

- Adicionar receitas e despesas (valor, descrição, categoria e data)
- Listar lançamentos
- Remover um lançamento pelo id
- Resumo de um mês: receitas, despesas, resultado do mês, acumulado e saldo atual
- Dados salvos automaticamente em `dados.txt` e carregados ao abrir o programa

O arquivo `dados.txt` fica só no seu computador e não é enviado ao GitHub.

## Estrutura do projeto

```
include/   cabeçalhos (.hpp)
src/       implementação (.cpp) e main
tests/     programas de teste
docs/      diagramas e documentação
```

## Roteiro

- [x] núcleo em C++ com menu de console e dados salvos em arquivo
- [ ] Versão 1b: interface web com gráficos mensal e acumulado
- [ ] Versão 2: categorias, edição, filtro e busca
- [ ] Versão 3: backup e exportação em CSV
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

No Windows (PowerShell), use `.\financeiro`.

Formatos aceitos nas entradas do menu:

- Valor: `180,50`, `180.5` ou `180`
- Data: `DD/MM/AAAA`
- Mês: `MM/AAAA`

## Autor

Pedro Silva de Aquino  
[github.com/PedroSAquino](https://github.com/PedroSAquino)
