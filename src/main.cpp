#include <iostream>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    Carteira carteira;
    carteira.adicionar(std::make_unique<Receita>("2026-12-05", "Bolsa", "Renda", 70000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-10", "Onibus", "Transporte", 5000));

    std::cout << "Saldo: " << carteira.saldo() << "\n";
    std::cout << "Remover 2: " << carteira.remover(2) << "\n";
    std::cout << "Saldo: " << carteira.saldo() << "\n";
    std::cout << "Remover 99: " << carteira.remover(99) << "\n";
    return 0;
}