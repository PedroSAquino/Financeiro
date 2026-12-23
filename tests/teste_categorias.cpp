#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"
#include "Formatacao.hpp"

int main() {
    Carteira c;
    c.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    c.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18050));
    c.adicionar(std::make_unique<Despesa>("2026-12-09", "Padaria", "Alimentacao", 2500));
    c.adicionar(std::make_unique<Despesa>("2026-12-10", "Aluguel", "Moradia", 150000));
    c.adicionar(std::make_unique<Despesa>("2026-11-10", "Aluguel", "Moradia", 150000));

    auto totais = c.gastoPorCategoria("2026-12");
    for (const auto& par : totais) {
        std::cout << par.first << ": " << formatarCentavos(par.second) << "\n";
    }
    return 0;
}