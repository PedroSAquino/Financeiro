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

long long converterValor(const std::string& texto){
  const std::string erro = "Digite o valor no formato: 180,50";
  if(texto.empty()){
    throw std::invalid_argument(erro);
  }
  std::string copia = texto;
  for(char& c : copia){
    if(c == '.'){
      c = ',';
    }
  }
  std::string reais;
  std::string centavos;
  size_t pos = copia.find(',');
  if (pos == std::string::npos) {
     reais = copia;
     centavos = "00";
  } else {
     reais = copia.substr(0, pos);
     centavos = copia.substr(pos + 1);
 }
 if(reais.empty() || !soDigito(reais) || reais.size() > 12){
  throw std::invalid_argument(erro);
 }
 if(centavos.empty() || !soDigito(centavos) || centavos.size() > 2){
  throw std::invalid_argument(erro);
 }
 if (centavos.size() == 1) {
    centavos += "0";
}

  return std::stoll(reais) * 100 + std::stoll(centavos);
}

std::string converterMes(const std::string& texto){
 const std::string erro = "Digite o mês no formato: MM/AAAA";
 if(texto.size() != 7 || texto[2] != '/'){
  throw std::invalid_argument(erro);
 }
 std::string mes = texto.substr(0,2);
 std::string ano = texto.substr(3, 4);
 if(!soDigito(mes) || !soDigito(ano)){
  throw std::invalid_argument(erro);
 }
 int numero = std::stoi(mes);
 if(numero < 1 || numero > 12){
  throw std::invalid_argument(erro);
 } 

 return ano + "-" + mes;
}