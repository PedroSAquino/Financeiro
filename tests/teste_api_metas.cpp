#include <iostream>
#include "Api.hpp"

int main() {
    Api api;
    std::cout << api.adicionarMeta("Viagem", "2000,00") << "\n";   // vazio
    std::cout << api.adicionarMeta("Viagem", "500") << "\n";       // erro
    std::cout << api.depositarMeta("Viagem", "500,00") << "\n";    // vazio
    std::cout << api.depositarMeta("Carro", "10") << "\n";         // erro
    std::cout << api.metasJson() << "\n";
    std::cout << api.exportarMetas();
    Api copia;
    std::cout << copia.importarMetas(api.exportarMetas()) << "\n";  // vazio
    std::cout << copia.metasJson() << "\n";   // igual ao original
    std::cout << api.removerMeta("Carro") << "\n";   // erro
    std::cout << api.removerMeta("Viagem") << "\n";  // vazio
    std::cout << api.metasJson() << "\n";            // []
}