#include <iostream>
#include <stdexcept>
#include "ContasFixas.hpp"

int main() {
    ContasFixas c;
    c.adicionarConta("Cemig");
    c.adicionarConta("Condominio");
    std::cout << c.contas().size() << "\n";            // esperado: 2

    try { c.adicionarConta("Cemig"); }
    catch (const std::invalid_argument& e) { std::cout << "erro1\n"; }   // esperado: erro1
    try { c.adicionarConta(""); }
    catch (const std::invalid_argument& e) { std::cout << "erro2\n"; }   // esperado: erro2
    try { c.adicionarConta("A;B"); }
    catch (const std::invalid_argument& e) { std::cout << "erro3\n"; }   // esperado: erro3

    std::cout << c.removerConta("Cemig") << c.removerConta("Luz") << "\n"; // esperado: 10
    std::cout << c.contas().size() << "\n";            // esperado: 1
    return 0;
}