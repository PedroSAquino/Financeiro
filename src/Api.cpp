#include <memory>
#include <stdexcept>
#include <sstream>
#include <vector>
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

static std::string listaParaJson(const std::vector<const Transacao*>& lista){
    std::ostringstream saida;
    saida << "[";
    bool primeiro = true;
    for (const Transacao* t : lista) {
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
    std::vector<const Transacao*> todos;
    for (const auto& t : _carteira.transacoes()) {
        todos.push_back(t.get());
    }
    return listaParaJson(todos);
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

std::string Api::resumoJson(const std::string& mes) const {
    try {
        std::string chave = converterMes(mes);
        long long receitas  = _carteira.totalReceitas(chave);
        long long despesas  = _carteira.totalDespesas(chave);
        long long acumulado = _carteira.acumuladoAte(chave);
        long long saldo     = _carteira.saldo();
        auto porCategoria   = _carteira.gastoPorCategoria(chave);
        std::ostringstream saida;
        saida << "{\"receitas\":" << receitas
              << ",\"despesas\":" << despesas
              << ",\"resultado\":" << (receitas - despesas)
              << ",\"acumulado\":" << acumulado
              << ",\"saldo\":" << saldo
              << ",\"categorias\":[";
        bool primeiro = true;
        for (const auto& par : porCategoria) {
            if (!primeiro) {
                saida << ",";
            }
            primeiro = false;
            saida << "{\"categoria\":\"" << escaparJson(par.first)
                  << "\",\"centavos\":" << par.second << "}";
        }
        saida << "]}";
        return saida.str();
    } catch (const std::invalid_argument& erro) {
        return std::string("{\"erro\":\"") + escaparJson(erro.what()) + "\"}";
    }
}
std::string Api::buscarJson(const std::string& texto) const{
 return listaParaJson(_carteira.buscar(texto));
}

std::string Api::filtrarJson(const std::string& mes) const {
    try {
        std::string chave = converterMes(mes);                                  
        return listaParaJson(_carteira.filtrarPorMes(chave));       
    } catch (const std::invalid_argument& erro) {
        return std::string("{\"erro\":\"") + escaparJson(erro.what()) + "\"}";
    }
}

std::string Api::exportarDados() const{
    return _carteira.serializar();
}

std::string Api::importarDados(const std::string& texto) {
    Carteira temporaria;
    if (!temporaria.carregarTexto(texto)) {              
        return "Dados inválidos";
    }
    _carteira = std::move(temporaria);            
    return "";
}

std::string Api::exportarCsv() const {
    return _carteira.csv();
}

std::string Api::adicionarConta(const std::string& nome) {
    try {
        _contasFixas.adicionarConta(nome);
        return "";
    } catch (const std::invalid_argument& e) {
        return e.what();
    }
}

std::string Api::removerConta(const std::string& nome) {
    if (!_contasFixas.removerConta(nome)) {
        return "Conta não encontrada";
    }
    return "";
}

std::string Api::marcarConta(const std::string& conta, const std::string& mes, bool paga) {
    try {
        std::string m = converterMes(mes);
        _contasFixas.marcar(conta, m, paga);
        return "";
    } catch (const std::invalid_argument& e) {
        return e.what();
    }
}

std::string Api::contasJson(const std::string& mes) const {
    try {
        std::string m = converterMes(mes);
        std::string json = "[";
        bool primeiro = true;
        for (const auto& nome : _contasFixas.contas()) {
            if (!primeiro) json += ",";
            primeiro = false;
            json += "{\"nome\":\"" + escaparJson(nome) + "\",\"paga\":"
                  + (_contasFixas.estaPaga(nome, m) ? "true" : "false") + "}";
        }
        json += "]";
        return json;
    } catch (const std::invalid_argument& e) {
        return std::string("{\"erro\":\"") + escaparJson(e.what()) + "\"}";
    }
}

std::string Api::exportarContas() const {
    return _contasFixas.serializar();
}

std::string Api::importarContas(const std::string& texto) {
    if (!_contasFixas.carregarTexto(texto)) {
        return "Dados inválidos";
    }
    return "";
}

std::string Api::adicionarMeta(const std::string& nome, const std::string& alvo){
    for(const Meta& m : _metas){
        if(m.getNome() == nome){
            return "Já existe uma meta com esse nome";
         }
     }
     try{
        long long centavos = converterValor(alvo);
        _metas.push_back(Meta(nome, centavos));
    }
    catch (const std::exception& e){
        return e.what();
    }
    return "";
}

std::string Api::depositarMeta(const std::string&nome, const std::string& valor){
    for(Meta& m : _metas){
        if(m.getNome() == nome){
            try{
                m.depositar(converterValor(valor));
            } catch(const std::exception& e){
                return e.what();
            }
            return "";
        }
    }
    return "Nome não encontrado";
}

std::string Api::metasJson() const{
    std::string json = "[";
    for(std::size_t i = 0; i<_metas.size(); i++){
        const Meta& m = _metas[i];   
        if (i > 0) {
            json += ",";
        }
        json += "{\"nome\":\"" + escaparJson(m.getNome()) + "\"";
        json += ",\"alvo\":" + std::to_string(m.getAlvo());
        json += ",\"guardado\":" + std::to_string(m.getGuardado());
        json += ",\"percentual\":" + std::to_string(m.percentual());
        json += "}";
    }
    json += "]";
    return json;
}

std::string Api::exportarMetas() const{
    std::string texto;
    for(const Meta& m: _metas){
        texto += "M;" + m.getNome() + ";" + std::to_string(m.getAlvo()) + ";"
                 + std::to_string(m.getGuardado()) + "\n";
    }
    return texto;
}

std::string Api::importarMetas(const std::string& texto){
    std::vector<Meta> temp;
    std::istringstream entrada(texto);
    std::string linha;
    try {
        while(std::getline(entrada,linha)){
            if(linha.empty()){
                continue;
            }
            std::istringstream campos(linha);
            std::string tipo, nome, alvo, guardado;
            std::getline(campos, tipo, ';');
            std::getline(campos, nome, ';');
            std::getline(campos, alvo, ';');
            std::getline(campos, guardado);
            if(tipo != "M"){
                return "Linha de meta inválida";
            }
            Meta m(nome, std::stoll(alvo));
            long long valor = std::stoll(guardado);
            if(valor > 0){
                m.depositar(valor);
            }
            temp.push_back(m);
        }
    } catch (const std::exception&){
        return "Arquivo de metas inválido.";
    }
    _metas = temp;
    return "";
}

std::string Api::removerMeta(const std::string& nome){
    for(std::size_t i = 0; i < _metas.size(); i++){
        if(_metas[i].getNome() == nome){
            _metas.erase(_metas.begin() + i);
            return "";
        }
    }
    return "Meta não encontrada";
}