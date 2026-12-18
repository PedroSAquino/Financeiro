#ifndef MENU_HPP
#define MENU_HPP
#include "Carteira.hpp"

class Menu {
 private:
  Carteira& _carteira;
  void mostrarOpcoes() const;
  void listar() const;
  void adicionar(bool ehReceita);
  void remover();
  void resumo() const;
 public:
  Menu(Carteira& carteira); 
  void executar();
}; 


#endif