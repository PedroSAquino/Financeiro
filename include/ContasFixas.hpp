#ifndef CONTASFIXAS_HPP
#define CONTASFIXAS_HPP
#include <vector>
#include <string>

class ContasFixas{
 private:
  std::vector<std::string> _contas;
 public:
  void adicionarConta(const std::string& nome);
  bool removerConta(const std::string& nome);
  const std::vector<std::string>& contas() const;
};


#endif