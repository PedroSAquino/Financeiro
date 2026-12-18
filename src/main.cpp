#include "Carteira.hpp"
#include "Menu.hpp"

int main() {
    Carteira carteira;
    Menu menu(carteira);
    menu.executar();
    return 0;
}