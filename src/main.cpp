#include <iostream>
#include <fstream>
#include <string>
#include "Carteira.hpp"
#include "Menu.hpp"

int main() {
    const std::string arquivo = "dados.txt";
    Carteira carteira;
    std::ifstream teste(arquivo);
    bool existe = teste.is_open();            
    teste.close();
    if (existe && !carteira.carregar(arquivo)) {    
        std::cout << "Erro ao ler " << arquivo << ". Verifique o arquivo.\n";
        return 1;
    }
    Menu menu(carteira, arquivo);
    menu.executar();
    return 0;
}