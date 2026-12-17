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
void testarValor(const std::string& texto) {
    try {
        std::cout << "[" << texto << "] -> " << converterValor(texto) << "\n";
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
    testarValor("180,50");
    testarValor("180.5");
    testarValor("180");
    testarValor("5,05");
    testarValor("5,5");
    testarValor("abc");
    testarValor("1,234");
    testarValor("");
    testarValor("-5");
    return 0;
}