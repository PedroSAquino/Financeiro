#include "Receita.hpp"

Receita::Receita(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos) :
         Transacao(data, descricao, categoria, centavos) {}

long long Receita:: impacto() const {
    return getCentavos();
}