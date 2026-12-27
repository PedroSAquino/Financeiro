#include <iostream>
#include "ContasFixas.hpp"

int main() {
    ContasFixas c;
    c.adicionarConta("Cemig");
    c.marcar("Cemig", "2026-12", true);
    c.removerConta("Cemig");
    std::cout << c.serializar().size();                 // esperado: 0
    c.adicionarConta("Cemig");
    std::cout << c.estaPaga("Cemig", "2026-12") << "\n"; // esperado: 0

    ContasFixas d;
    std::cout << d.carregarTexto(c.serializar()) << "\n"; // esperado: 1
    return 0;
}