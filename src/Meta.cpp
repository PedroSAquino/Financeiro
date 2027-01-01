#include "Meta.hpp"
#include <stdexcept>

Meta::Meta(const std::string& nome, long long alvo) : _nome(nome), _alvo(alvo){
    if(nome.empty()){
        throw std::invalid_argument("Preencha o nome da meta");
    }
    if(alvo <= 0){
        throw std::invalid_argument("A meta deve ter um valor maior que 0");
    }
    if(nome.find(';') != std::string::npos){
        throw std::invalid_argument("Nome não pode ter ';'");
    }
}

void Meta::depositar(long long centavos){
   if(centavos <= 0){
    throw std::invalid_argument("Deposite um valor maior que 0");
   } 
   _guardado = _guardado + centavos;
}

int Meta::percentual() const{
 long long p = _guardado * 100 / _alvo;
 if(p>100){
    p = 100;
 }
 return static_cast<int>(p);
}

const std::string& Meta::getNome() const{
    return _nome;
}

long long Meta::getAlvo() const{
    return _alvo;
}

long long Meta::getGuardado() const{
    return _guardado;
}