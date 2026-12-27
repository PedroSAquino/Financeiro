#include <iostream>
#include "Api.hpp"

int main() {
    Api a;
    a.adicionarConta("Cemig");
    a.marcarConta("Cemig", "12/2026", true);
    std::string t = a.exportarContas();
    std::cout << t;

    Api b;
    std::cout << b.importarContas(t).empty();
    std::cout << b.contasJson("12/2026") << "\n";
    std::cout << b.importarContas("lixo").empty() << "\n";
    return 0;
}