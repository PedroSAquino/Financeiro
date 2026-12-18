#include "Menu.hpp"
#include "Formatacao.hpp"
#include <iostream>


Menu::Menu(Carteira& carteira) : _carteira(carteira) {}

void Menu::mostrarOpcoes() const { 
  std::cout << "\n=== Minhas Financas ===" << std::endl;  
  std::cout << "1. Adicionar Receita" << std::endl;
  std::cout << "2. Adicionar Despesa" << std::endl;
  std::cout << "3. Listar lançamento" << std::endl;
  std::cout << "4. Remover lançamento" << std::endl;
  std::cout << "5. Resumo do mês" << std::endl;
  std::cout << "0. Sair" << std::endl;
  std::cout << "O que deseja fazer? ";
}

void Menu::listar() const {
    if (_carteira.transacoes().empty()) {
        std::cout << "Nenhum lancamento\n";
        return;
    }

    for (const auto& t : _carteira.transacoes()) {
        std::cout << t->getId() << " | "
                  << t->getData() << " | "
                  << t->getDescricao() << " | "
                  << formatarCentavos(t->impacto()) << "\n";
    }
}

void Menu::adicionar(bool ehReceita) {
    std::cout << (ehReceita ? "Receita" : "Despesa") << ": em construcao\n";
}

void Menu::remover() {
    std::cout << "Remover: em construcao\n";
}

void Menu::resumo() const {
    std::cout << "Resumo: em construcao\n";
}

void Menu::executar(){
  int opcao = -1;
  while(opcao != 0){
    mostrarOpcoes();
    std::cin >> opcao;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Entrada Inválida" << std::endl;
        continue;
    }
    std::cin.ignore(10000, '\n');   
    if(opcao == 1){
        adicionar(true);
    }
    else if(opcao == 2){
        adicionar(false);
    }
    else if(opcao == 3){
        listar();
    }
    else if(opcao == 4){
        remover();
    }
    else if(opcao == 5){
        resumo();
    }
    else if(opcao == 0){
        std::cout << "Até logo!" << std:: endl;
    }
    else {
        std::cout << "Opção inválida" << std::endl;
    }
  }
}