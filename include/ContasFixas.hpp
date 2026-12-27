#ifndef CONTASFIXAS_HPP
#define CONTASFIXAS_HPP
#include <vector>
#include <string>
#include <set>

class ContasFixas{
 private:
  std::vector<std::string> _contas;
  std::set<std::string> _pagas;
 public:
  void adicionarConta(const std::string& nome);
  bool removerConta(const std::string& nome);
  const std::vector<std::string>& contas() const;
  void marcar(const std::string& conta, const std::string& mes, bool paga);
  bool estaPaga(const std::string& conta, const std::string& mes) const;
  std::string serializar() const;
  bool carregarTexto(const std::string& texto);
};


#endif