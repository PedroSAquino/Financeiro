#include "Transacao.hpp"

Transacao::Transacao(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos) :
    _id(0), _data(data), _descricao(descricao), _categoria(categoria), _centavos(centavos) {}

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