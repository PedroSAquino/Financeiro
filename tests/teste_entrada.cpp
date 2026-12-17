#include <iostream>
#include <stdexcept>
#include "Entrada.hpp"

void testarData(const std::string& texto) {
    try {
        std::cout << "[" << texto << "] -> " << converterData(texto) << "\n";
    } catch (const std::invalid_argument& erro) {
        std::cout << "[" << texto << "] erro: " << erro.what() << "\n";
    }
}

int main() {
    testarData("08/12/2026");
    testarData("2026-12-08");
    testarData("8/12/2026");
    testarData("ab/cd/efgh");
    testarData("");
    return 0;
}