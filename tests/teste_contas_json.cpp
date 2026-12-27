#include <iostream>
#include "Api.hpp"

int main() {
    Api api;
    api.adicionarConta("Cemig");
    api.adicionarConta("Condominio");
    api.marcarConta("Cemig", "12/2026", true);
    std::cout << api.contasJson("12/2026") << "\n";
    std::cout << api.contasJson("11/2026") << "\n";
    std::cout << api.contasJson("13/2026") << "\n";
    return 0;
}