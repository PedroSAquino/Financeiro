#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    Carteira c;
    c.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    c.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18050));

    std::string texto = c.serializar();
    std::cout << texto;
    return 0;
}