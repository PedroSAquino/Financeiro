#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    Carteira c;
    c.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    c.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18050));
    c.adicionar(std::make_unique<Despesa>("2026-12-09", "Padaria", "Alimentacao", 2500));

    auto achados = c.buscar("Alimentacao");
    std::cout << "Achados: " << achados.size() << "\n";   // esperado: 2
    for (const Transacao* t : achados) {
        std::cout << t->getId() << " " << t->getDescricao() << "\n";
    }

    std::cout << "Achados: " << c.buscar("xyz").size() << "\n";    // esperado: 0
    std::cout << "Achados: " << c.buscar("Merc").size() << "\n";   // esperado: 1
    return 0;
}