#ifndef API_HPP
#define API_HPP
#include <string>
#include "Carteira.hpp"
#include "ContasFixas.hpp"

class Api {
 private:
  Carteira _carteira;
  ContasFixas _contasFixas;
 public:
  std::string adicionar(bool ehReceita, const std::string& descricao, const std::string& categoria, const std::string& valor, const std::string& data);
  std::string saldo() const;  
  std::string listarJson() const;   
  std::string remover(int id);
  std::string editar(int id, bool ehReceita, const std::string& descricao, const std::string& categoria, const std::string& valor, const std::string& data);
  std::string resumoJson(const std::string& mes) const;
  std::string buscarJson(const std::string& texto) const;
  std::string filtrarJson(const std::string& texto) const;
  std::string exportarDados() const;
  std::string importarDados(const std::string& texto);
  std::string exportarCsv() const;
  std::string adicionarConta(const std::string& nome);
  std::string removerConta(const std::string& nome);
  std::string marcarConta(const std::string& conta, const std::string& mes, bool paga);
  std::string contasJson(const std::string& mes) const;
  std::string exportarContas() const;
  std::string importarContas(const std::string& texto);
};



#endif