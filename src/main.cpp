#include <iostream>
#include <stdexcept>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

void testarData(Carteira& carteira, const std::string& data) {
    try {
        carteira.adicionar(std::make_unique<Receita>(data, "Teste", "Outros", 1000));
        std::cout << "[" << data << "] aceita\n";
    } catch (const std::invalid_argument& erro) {
        std::cout << "[" << data << "] erro: " << erro.what() << "\n";
    }
}

int main() {
    Carteira carteira;

    testarData(carteira, "2026-12-08");
    testarData(carteira, "2026-12-8");
    testarData(carteira, "08/12/2026");
    testarData(carteira, "abcd-ef-gh");
    testarData(carteira, "");
     
    try {
        carteira.adicionar(std::make_unique<Despesa>("2026-12-08", "Teste", "Outros", 0));
    } catch (const std::invalid_argument& erro) {
        std::cout << "Valor zero: " << erro.what() << "\n";
    }

    try {
        carteira.adicionar(std::make_unique<Despesa>("2026-12-08", "", "Outros", 500));
    } catch (const std::invalid_argument& erro) {
        std::cout << "Descricao vazia: " << erro.what() << "\n";
    }

    std::cout << "Saldo final: " << carteira.saldo() << "\n";
    return 0;
}