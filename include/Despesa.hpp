#ifndef DESPESA_HPP
#define DESPESA_HPP
#include "Transacao.hpp"

class Despesa : public Transacao{
 public:
  Despesa(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos);
  long long impacto() const override;
};




#endif