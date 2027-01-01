#ifndef META_HPP
#define META_HPP
#include <string>

class Meta {
  private:
    std::string _nome;
    long long _alvo;
    long long _guardado = 0;
  public:
    Meta(const std::string& nome, long long alvo );
    void depositar(long long centavos);
    int percentual() const;
    const std::string& getNome() const;
    long long getAlvo() const;
    long long getGuardado() const;
};


#endif