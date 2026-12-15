#ifndef TRANSACAO_HPP
#define TRANSACAO_HPP

#include <string> 

class Transacao {
 protected:
   int _id;
   std::string _data;
   std::string _descricao;
   std::string _categoria;
   long long _centavos;
  public:
   Transacao(const std::string& data, const std::string& descricao, const std::string& categoria, long long centavos);
   virtual ~Transacao() = default;
   //getters
    int getId() const;
    std::string getData() const;
    std::string getDescricao() const;
    std::string getCategoria() const;
    long long getCentavos() const;
   //outras funcoes
    virtual long long impacto() const = 0;
    void setId(int id);
};
#endif