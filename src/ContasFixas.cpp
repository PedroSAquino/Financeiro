#include "ContasFixas.hpp"
#include <algorithm>
#include <stdexcept>

void ContasFixas::adicionarConta(const std::string& nome){
  if(nome.empty()){
    throw std::invalid_argument("Nome vazio");
  }
  if(nome.find(';') != std::string::npos){
    throw std::invalid_argument("Não use ponto e vírgula ';' no nome");
  }
  if(std::find(_contas.begin(), _contas.end(), nome) != _contas.end()){
    throw std::invalid_argument("Conta já existe");
  }
  _contas.push_back(nome);
}

bool ContasFixas::removerConta(const std::string& nome){
 auto it = std::find(_contas.begin(), _contas.end(), nome);
 if(it == _contas.end()){
    return false;
 }
 _contas.erase(it);
 return true;
} 

const std::vector<std::string>& ContasFixas::contas() const{
 return _contas;
}