#include <iostream>
#include "Api.hpp"

int main() {
    Api api;
    std::cout << "[" << api.adicionar(true, "Salario", "Trabalho", "3000,00", "05/12/2026") << "]\n";
    std::cout << "[" << api.adicionar(false, "Mercado", "Alimentacao", "abc", "08/12/2026") << "]\n";
    std::cout << "[" << api.adicionar(false, "Mercado", "Alimentacao", "180,50", "08/12/2026") << "]\n";
    std::cout << api.saldo() << "\n";
    std::cout << api.listarJson() << "\n";
    std::cout << "[" << api.remover(1) << "]\n";     
    std::cout << "[" << api.remover(99) << "]\n";    
    std::cout << api.listarJson() << "\n";           
    return 0;
}