#include <iostream>
#include "Meta.hpp"

int main() {
    Meta m("Viagem", 200000);
    m.depositar(50000);
    std::cout << m.percentual() << " (esperado ___)\n";
    std::cout << m.getAlvo() << " (esperado ___)\n";

    m.depositar(300000);
    std::cout << m.percentual() << " (esperado ___)\n";

    try {
        m.depositar(0);
        std::cout << "ERRO: aceitou zero\n";
    } catch (const std::exception& e) {
        std::cout << "OK: " << e.what() << "\n";
    }
}