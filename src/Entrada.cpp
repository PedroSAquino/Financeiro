#include "Entrada.hpp"
#include <cctype>
#include <stdexcept>

static bool soDigito(const std::string& texto){
   for (char c : texto){
    if(!std::isdigit(static_cast<unsigned char>(c))){
        return false;
    }
   }
   return true;
}

std::string converterData(const std::string& texto){
  if(texto.size() != 10 || texto[2] != '/' || texto[5] != '/'){
    throw std::invalid_argument("Digite a data no formato DD/MM/AAAA");
  }
  std::string dia = texto.substr(0,2);
  std::string mes = texto.substr(3,2);
  std::string ano = texto.substr(6,4);
  if(!soDigito(dia) || !soDigito(mes) || !soDigito(ano)){
    throw std::invalid_argument("A data deve ter apenas numeros e barras");
  }
  return ano + '-' + mes + '-' + dia;
}