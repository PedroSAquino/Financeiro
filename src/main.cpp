#include "Carteira.hpp"
#include "Menu.hpp"

int main() {
    Carteira carteira;
    carteira.carregar("dados.txt");      // 1) qual metodo le do arquivo?
    Menu menu(carteira, "dados.txt");
    menu.executar();
    return 0;
}