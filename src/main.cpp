#include <iostream>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

int main() {
    Carteira carteira;
    carteira.adicionar(std::make_unique<Receita>("2026-11-20", "Freelance", "Renda", 20000));
    carteira.adicionar(std::make_unique<Receita>("2026-12-05", "Bolsa", "Renda", 70000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-10", "Onibus", "Transporte", 5000));
    carteira.adicionar(std::make_unique<Despesa>("2026-11-25", "Cinema", "Lazer", 4000));

    std::cout << "Saldo: " << carteira.saldo() << "\n";
    std::cout << "Receitas 2026-12: " << carteira.totalReceitas("2026-12") << "\n";
    std::cout << "Despesas 2026-12: " << carteira.totalDespesas("2026-12") << "\n";
    std::cout << "Receitas 2026-11: " << carteira.totalReceitas("2026-11") << "\n";
    std::cout << "Despesas 2026-11: " << carteira.totalDespesas("2026-11") << "\n";
    std::cout << "Receitas 2026-10: " << carteira.totalReceitas("2026-10") << "\n";

    std::cout << "Acumulado ate 2026-10: " << carteira.acumuladoAte("2026-10") << "\n";
    std::cout << "Acumulado ate 2026-11: " << carteira.acumuladoAte("2026-11") << "\n";
    std::cout << "Acumulado ate 2026-12: " << carteira.acumuladoAte("2026-12") << "\n";

    std::cout << "Remover 3: " << carteira.remover(3) << "\n";
    std::cout << "Saldo: " << carteira.saldo() << "\n";
    std::cout << "Despesas 2026-12: " << carteira.totalDespesas("2026-12") << "\n";
    std::cout << "Acumulado ate 2026-12: " << carteira.acumuladoAte("2026-12") << "\n";
    std::cout << "Remover 99: " << carteira.remover(99) << "\n";
    return 0;
}