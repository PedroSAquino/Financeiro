#ifndef MENU_HPP
#define MENU_HPP
#include "Carteira.hpp"
#include <string>
#include <memory>

class Menu {
 private:
  Carteira& _carteira;
  std::string _arquivo;
  void mostrarOpcoes() const;
  void mostrarLista(const std::vector<const Transacao*>& lista) const;
  void listar() const;
  void adicionar(bool ehReceita);
  void remover();
  void buscar() const;
  void resumo() const;
  void listarPorMes() const;
  void editar();
  std::unique_ptr<Transacao> lerLancamento(bool ehReceita) const;
  void exportar() const;
  void backup() const;
  void restaurar();
 public:
  Menu(Carteira& carteira, const std::string& arquivo);
  void executar();
}; 


#endif