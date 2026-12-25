#include <memory>
#include <stdexcept>
#include <sstream>
#include "Api.hpp"
#include "Entrada.hpp"
#include "Formatacao.hpp"  
#include "Receita.hpp"
#include "Despesa.hpp"

static std::string escaparJson(const std::string& texto){
    std::string resultado;
    for(const char& c : texto){
        if( c == '"' || c == '\\'){
         resultado += '\\';
        }
        resultado += c;
    }
    return resultado;
}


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

std::string Api::listarJson() const {
    std::ostringstream saida;
    saida << "[";
    bool primeiro = true;
    for (const auto& t : _carteira.transacoes()) {
        if (!primeiro) {
            saida << ",";
        }
        primeiro = false;

        char tipo = (t->impacto() > 0) ? 'R' : 'D';
        saida << "{\"id\":" << t->getId()
              << ",\"tipo\":\"" << tipo << "\""
              << ",\"data\":\"" << t->getData() << "\""
              << ",\"descricao\":\"" << escaparJson(t->getDescricao()) << "\""
              << ",\"categoria\":\"" << escaparJson(t->getCategoria()) << "\""
              << ",\"centavos\":" << t->impacto()
              << ",\"valor\":\"" << formatarCentavos(t->impacto()) << "\""
              << "}";
    }
    saida << "]";
    return saida.str();
}

std::string Api::remover(int id){
    if(_carteira.remover(id)){
        return "";
    }
    else{
        return "Id não encontrado";
    }
}

std::string Api::editar(int id, bool ehReceita, const std::string& descricao,
                        const std::string& categoria, const std::string& valor,
                        const std::string& data) {
    try {
        long long centavos = converterValor(valor);                
        std::string dataInterna = converterData(data);         
        std::unique_ptr<Transacao> nova;
        if (ehReceita) {
            nova = std::make_unique<Receita>(dataInterna, descricao, categoria, centavos);   
        } else {
            nova = std::make_unique<Despesa>(dataInterna, descricao, categoria, centavos);  
        }
        if (_carteira.editar(id, std::move(nova))) {        
            return "";
        }
        return "Id nao encontrado";
    } catch (const std::invalid_argument& erro) {
        return erro.what();                            
    }
}