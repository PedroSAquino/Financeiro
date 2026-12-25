#include <memory>
#include <stdexcept>
#include "Api.hpp"
#include "Entrada.hpp"
#include "Formatacao.hpp"  
#include "Receita.hpp"
#include "Despesa.hpp"

std::string Api::adicionar(bool ehReceita, const std::string& descricao, const std::string& categoria, const std::string& valor, const std::string& data){
    try{
       long long centavos = converterValor(valor);
       std::string dataInterna = converterData(data);
    if (ehReceita) {
        _carteira.adicionar(std::make_unique<Receita>(dataInterna, descricao, categoria, centavos));
    } else {
        _carteira.adicionar(std::make_unique<Despesa>(dataInterna, descricao, categoria, centavos));
    }
    return "";
    } catch (const std::invalid_argument& erro) {
        return erro.what();
    }
}  

std::string Api::saldo() const {
    return formatarCentavos(_carteira.saldo());
}