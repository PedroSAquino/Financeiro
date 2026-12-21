#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    Carteira c;
    c.adicionar(std::make_unique<Despesa>("2026-11-10", "Aluguel", "Moradia", 150000));
    c.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    c.adicionar(std::make_unique<Despesa>("2026-12-20", "Mercado", "Alimentacao", 18050));

    auto dezembro = c.filtrarPorMes("2026-12");
    std::cout << "Dezembro: " << dezembro.size() << "\n";     // esperado: 2
    for (const Transacao* t : dezembro) {
        std::cout << t->getId() << " " << t->getData() << " " << t->getDescricao() << "\n";
    }

    std::cout << "Novembro: " << c.filtrarPorMes("2026-11").size() << "\n";   // esperado: 1
    std::cout << "Janeiro: " << c.filtrarPorMes("2027-01").size() << "\n";    // esperado: 0
    return 0;
}