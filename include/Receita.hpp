#ifndef RECEITA_HPP
#define RECEITA_HPP
#include "Transacao.hpp"

class Receita : public Transacao{
 public:
  Receita(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos);
  long long impacto() const override;
};

#endif