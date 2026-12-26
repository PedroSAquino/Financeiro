#include "ContasFixas.hpp"
#include <algorithm>
#include <stdexcept>

static std::string chave(const std::string& conta, const std::string& mes){
    return conta + ";" + mes;
}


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

void ContasFixas:: marcar(const std::string& conta, const std::string& mes, bool paga){
    if(std::find(_contas.begin(), _contas.end(), conta) == _contas.end()){
        throw std::invalid_argument("Conta não encontrada");
    }
    if(paga){
        _pagas.insert(chave(conta, mes));
    } else {
        _pagas.erase(chave(conta, mes)); 
    }   
}

bool ContasFixas::estaPaga(const std::string& conta, const std::string& mes) const{
    return _pagas.count(chave(conta, mes)) > 0;
}