#include <iostream>
#include "Carteira.hpp"
#include "Formatacao.hpp"

int main() {
    Carteira c;
    if (!c.carregar("teste_salvar.txt")) {
        std::cout << "Falhou\n";
        return 1;
    }
    std::cout << "Lancamentos: " << c.transacoes().size() << "\n";
    std::cout << "Saldo: " << formatarCentavos(c.saldo()) << "\n";
    return 0;
}