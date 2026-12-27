#include <iostream>
#include "Api.hpp"

int main() {
    Api api;
    std::cout << api.adicionarConta("Cemig").empty();               // 1
    std::cout << api.adicionarConta("Cemig").empty();               // 0 (ja existe)
    std::cout << api.marcarConta("Cemig", "12/2026", true).empty(); // 1
    std::cout << api.marcarConta("Luz", "12/2026", true).empty();   // 0 (conta nao existe)
    std::cout << api.marcarConta("Cemig", "13/2026", true).empty(); // 0 (mes invalido)
    std::cout << api.removerConta("Cemig").empty();                 // 1
    std::cout << api.removerConta("Cemig").empty() << "\n";         // 0
    return 0;
}