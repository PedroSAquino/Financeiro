#include "Despesa.hpp"

Despesa::Despesa(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos) : 
        Transacao(data, descricao, categoria, centavos) {}

long long Despesa:: impacto() const{
    return -getCentavos();
}       