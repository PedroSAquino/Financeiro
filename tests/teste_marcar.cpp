#include <iostream>
#include <stdexcept>
#include "ContasFixas.hpp"

int main() {
    ContasFixas c;
    c.adicionarConta("Cemig");
    std::cout << c.estaPaga("Cemig", "2026-12");     // esperado: 0
    c.marcar("Cemig", "2026-12", true);
    std::cout << c.estaPaga("Cemig", "2026-12");     // esperado: 1
    std::cout << c.estaPaga("Cemig", "2026-11");     // esperado: 0
    c.marcar("Cemig", "2026-12", false);
    std::cout << c.estaPaga("Cemig", "2026-12") << "\n";  // esperado: 0

    try { c.marcar("Luz", "2026-12", true); }
    catch (const std::invalid_argument& e) { std::cout << "erro\n"; }  // esperado: erro
    return 0;
}