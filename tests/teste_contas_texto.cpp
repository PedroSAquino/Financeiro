#include <iostream>
#include "ContasFixas.hpp"

int main() {
    ContasFixas c;
    c.adicionarConta("Cemig");
    c.adicionarConta("Condominio");
    c.marcar("Cemig", "2026-12", true);
    std::string t = c.serializar();
    std::cout << t;

    ContasFixas d;
    std::cout << d.carregarTexto(t) << d.contas().size()
              << d.estaPaga("Cemig", "2026-12")
              << d.estaPaga("Condominio", "2026-12") << "\n";   // 1210

    ContasFixas e;
    e.adicionarConta("Luz");
    std::cout << e.carregarTexto("X;abc\n") << e.contas().size() << "\n";         // 01
    std::cout << e.carregarTexto("P;Gas;2026-12\n") << e.contas().size() << "\n"; // 01
    return 0;
}