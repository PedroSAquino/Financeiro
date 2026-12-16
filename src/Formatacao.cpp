#include "Formatacao.hpp"

//Converte um valor em centavos para texto em reais, no formato "180,50"
//Separa o valor com divisão inteira: / 100 dá os reais e % 100 dá os centavos
//Se os centavos forem menores que 10, acrescenta um zero à esquerda
//Valores negativos são tratados como positivos durante a montagem e recebem o sinal "-" só no final, para a divisão e o resto não saírem com sinais trocados.
std::string formatarCentavos(long long centavos) {
    bool negativo = false;
    if (centavos < 0) {
        negativo = true;
        centavos = -centavos;
    }

    long long reais = centavos / 100;
    long long resto = centavos % 100;

    std::string texto = std::to_string(reais) + ',';
    if (resto < 10) {
        texto += "0";
    }
    texto += std::to_string(resto);

    if (negativo) {
        texto = "-" + texto;
    }
    return texto;
}