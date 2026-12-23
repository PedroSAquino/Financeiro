#include "Transacao.hpp"
#include <stdexcept>
#include <cctype>

Transacao::Transacao(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos) :
    _id(0), _data(data), _descricao(descricao), _categoria(categoria), _centavos(centavos) {
    if(centavos <= 0){
        throw std::invalid_argument("O valor deve ser maior que 0");
    }
    if(descricao.empty()){
        throw std::invalid_argument("Você deve preencher o campo da descrição");
    }
    if(data.size() != 10 || data[4] != '-' || data[7] != '-' ){
        throw std::invalid_argument("A data deve seguir o formato AAAA-MM-DD");
    }
    for (int i = 0; i < 10; i++) {
      if (i == 4 || i == 7) continue;
      if (!std::isdigit(static_cast<unsigned char>(data[i]))) {
        throw std::invalid_argument("A data deve seguir o formato AAAA-MM-DD");
    }
    int mes = std::stoi(data.substr(5, 2));
    int dia = std::stoi(data.substr(8, 2));
    if (mes < 1 || mes > 12 || dia < 1 || dia > 31) {   
        throw std::invalid_argument("Data invalida");
    }
    }
    if(descricao.find(';') != std::string::npos || categoria.find(';') != std::string::npos){
        throw std::invalid_argument("Não use ponto e vírgula (;) no texto"); 
    }
}

int Transacao::getId() const {
    return _id;
}

std::string Transacao::getData() const {
    return _data;
}
std::string Transacao::getDescricao() const {
    return _descricao;
}
std::string Transacao::getCategoria() const{
    return _categoria;
}
long long Transacao::getCentavos() const{
    return _centavos;
}

void Transacao::setId(int id){
    _id = id;
}