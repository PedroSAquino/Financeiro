#ifndef MENU_HPP
#define MENU_HPP
#include "Carteira.hpp"
#include <string>

class Menu {
 private:
  Carteira& _carteira;
  std::string _arquivo;
  void mostrarOpcoes() const;
  void listar() const;
  void adicionar(bool ehReceita);
  void remover();
  void buscar() const;
  void resumo() const;
 public:
  Menu(Carteira& carteira, const std::string& arquivo);
  void executar();
}; 


#endif