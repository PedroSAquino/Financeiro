#include <iostream>
#include <memory>
#include <vector>
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    std::vector<std::unique_ptr<Transacao>> lista;

    lista.push_back(std::make_unique<Receita>("2026-12-05", "Bolsa", "Renda", 70000));
    lista.push_back(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18000));

    long long soma = 0;
    for (const auto& t : lista) {
        std::cout << t->getDescricao() << ": " << t->impacto() << "\n";
        soma += t->impacto();
    }

    std::cout << "Saldo: " << soma << "\n";
    return 0;
}