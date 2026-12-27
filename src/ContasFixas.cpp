#include "ContasFixas.hpp"
#include <algorithm>
#include <stdexcept>
#include <sstream>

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
 const std::string prefixo = nome + ";";
 for (auto p = _pagas.begin(); p != _pagas.end(); ) {
    if (p->compare(0, prefixo.size(), prefixo) == 0) {
        p = _pagas.erase(p);
    } else {
        ++p;
    }
    }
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

std::string ContasFixas::serializar() const {
    std::ostringstream saida;
    for (const auto& nome : _contas) {
        saida << "C;" << nome << "\n";
    }
    for (const auto& item : _pagas) {
        saida << "P;" << item << "\n";
    }
    return saida.str();
}

bool ContasFixas::carregarTexto(const std::string& texto) {
    ContasFixas temp;
    std::istringstream entrada(texto);
    std::string linha;
    while (std::getline(entrada, linha)) {
        if (linha.empty()) continue;
        if (linha.size() < 3 || linha[1] != ';') return false;
        char tipo = linha[0];
        std::string resto = linha.substr(2);
        try {
            if (tipo == 'C') {
                temp.adicionarConta(resto);
            } else if (tipo == 'P') {
                size_t pos = resto.find(';');
                if (pos == std::string::npos) return false;
                temp.marcar(resto.substr(0, pos), resto.substr(pos + 1), true);
            } else {
                return false;
            }
        } catch (const std::invalid_argument&) {
            return false;
        }
    }
    *this = temp;
    return true;
}