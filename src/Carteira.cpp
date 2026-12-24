#include "Carteira.hpp"
#include <utility>
#include <fstream>
#include <memory>
#include <cctype>
#include <sstream>
#include "Receita.hpp"
#include "Despesa.hpp"
#include "Formatacao.hpp"

static std::string minusculas(std::string texto) {
    for (char& c : texto) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));   // 1) a funcao que converte uma letra para minuscula
    }
    return texto;
}

Carteira::Carteira() : _proximoId(1) {}

//Adiciona uma transação à carteira
//Recebe um unique_ptr por valor e a Carteira passa a ser dona do objeto
//Antes de guardar, dá à transação o próximo id disponível
//Depois do std::move, o parâmetro fica vazio e não deve mais ser usado
void Carteira::adicionar(std::unique_ptr<Transacao> transacao) {
   transacao->setId(_proximoId);              
   _proximoId++;                              
   _transacoes.push_back(std::move(transacao)); 
}

//Calcula o saldo atual da carteira em centavos
//Soma o impacto() de todas as transações: as receitas entram com sinal positivo e as despesas com sinal negativo
//então não é preciso verificar o tipo de cada uma (polimorfismo).
//Se a carteira estiver vazia, o saldo é 0.
long long Carteira::saldo() const{
    long long total = 0;
    for (const auto& transacao : _transacoes) {
        total += transacao->impacto();
    }
    return total;
}

//Remove da carteira a transação que tem o id informado
//Devolve true se encontrou e removeu, ou false se nenhuma transação tem esse id
//O erase apaga também o objeto da memória, pois o unique_ptr é o dono
//O return true vem logo depois do erase porque o vetor mudou de tamanho e não podemos continuar percorrendo-o com o mesmo índice
//Serve para lançamentos errados em que o usuario deseja corrigir
bool Carteira::remover(int id) {
    for(size_t i = 0; i < _transacoes.size(); i++){
        if(_transacoes[i]->getId() ==  id){
            _transacoes.erase(_transacoes.begin() + i);
            return true;
        }
    }
    return false;
}

//Calcula o total de receitas de um mês em centavos
//O mês é informado no formato "AAAA-MM", por exemplo "2026-12"
//Só entram na soma as transações cuja data começa com esse mês (os 7 primeiros caracteres de "AAAA-MM-DD") e que aumentam o saldo,
//ou seja, as que têm impacto() positivo.
//Se não houver receitas no mês, devolve 0.
long long Carteira::totalReceitas(const std::string& mes) const {
    long long total = 0;
    for (const auto& transacao : _transacoes) {
        if (transacao->getData().substr(0, 7) == mes && transacao->impacto() > 0) {
            total += transacao->impacto();
        }
    }
    return total;
}

//Segue a lógica do total receitas
long long Carteira::totalDespesas(const std::string& mes) const{
    long long total = 0;
    for (const auto& transacao : _transacoes){
        if(transacao->getData().substr(0,7) == mes && transacao -> impacto() < 0){
            total -= transacao-> impacto();
        }
    }
    return total;
}

//Calcula o saldo acumulado até o fim de um mês em centavos
// Soma o impacto() de todas as transações cujo mês é igual ou anterior ao informado, então receitas somam e despesas subtraem
// Se não houver transações até esse mês, devolve 0.
long long Carteira::acumuladoAte(const std::string& mes) const {
    long long total = 0;
    for (const auto& transacao : _transacoes) {
        if (transacao->getData().substr(0,7) <= mes) {
            total += transacao->impacto();
        }
    }
    return total;
}
//Devolve a lista de transações apenas para leitura
const std::vector<std::unique_ptr<Transacao>>& Carteira::transacoes() const {
    return _transacoes;
}

bool Carteira:: salvar(const std::string& caminho) const{
  std::ofstream arquivo(caminho);
  if(!arquivo.is_open()){
    return false;
  }
  for(const auto& t: _transacoes){
    char tipo = (t->impacto() > 0) ? 'R' : 'D';
    arquivo << tipo << ";" << t->getData() << ";" << t->getDescricao() << ";" << t-> getCategoria() << ";" << t-> getCentavos() << '\n';
  }
  return true;
}

bool Carteira::carregar(const std::string& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        return false;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {                  
        if (linha.empty()) {
            continue;
        }
        std::istringstream campos(linha);
        std::string tipo, data, descricao, categoria, centavosTexto;
        std::getline(campos, tipo, ';');
        std::getline(campos, data, ';');
        std::getline(campos, descricao, ';');     
        std::getline(campos, categoria, ';');      
        std::getline(campos, centavosTexto);            
        try {
            long long centavos = std::stoll(centavosTexto);
            if (tipo == "R") {
                adicionar(std::make_unique<Receita>(data, descricao, categoria, centavos));
            } else if (tipo == "D") {
                adicionar(std::make_unique<Despesa>(data, descricao, categoria, centavos ));
            } else {
                return false;                             
            }
        } catch (const std::exception&) {
            return false;                                 
        }
    }
    return true;
}

std::vector<const Transacao*> Carteira::buscar(const std::string& texto) const {
    std::vector<const Transacao*> resultado;
    std::string procurado = minusculas(texto);
    for (const auto& t : _transacoes) {
        bool naDescricao = minusculas(t->getDescricao()).find(procurado) != std::string::npos;
        bool naCategoria = minusculas(t->getCategoria()).find(procurado) != std::string::npos;
        if (naDescricao || naCategoria) {
            resultado.push_back(t.get());
        }
    }
    return resultado;
}

std::vector<const Transacao*> Carteira:: filtrarPorMes(const std::string& mes) const{
    std::vector<const Transacao*> resultado;
    for(const auto& t : _transacoes){
        if(t-> getData().substr(0,7) == mes){
            resultado.push_back(t.get());
        }
    }
    return resultado;
}


std::map<std::string, long long> Carteira::gastoPorCategoria(const std::string& mes) const {
    std::map<std::string, long long> totais;
    for (const auto& t : _transacoes) {
        if (t->getData().substr(0, 7) == mes && t->impacto() < 0) {
            totais[t->getCategoria()] += t->getCentavos();
        }
    }
    return totais;
}

bool Carteira::editar(int id, std::unique_ptr<Transacao> nova){
    for(auto& t: _transacoes){
        if(t->getId() == id){
            nova -> setId(id);
            t = std::move(nova);
            return true;  
        }
    }
    return false;
}

bool Carteira::exportarCsv(const std::string& caminho) const{
    std::ofstream arquivo(caminho);
    if(!arquivo.is_open()){
        return false;
    }
    arquivo << "\xEF\xBB\xBF";
    arquivo << "Tipo;Data;Descricao;Categoria;Valor\n";
    for(const auto& t : _transacoes){
        std::string tipo = (t-> impacto() > 0) ? "Receita" : "Despesa";
        arquivo << tipo << ';' << t->getData() << ';' << t-> getDescricao()
                << ';' << t->getCategoria() << ';' << formatarCentavos(t->impacto()) << '\n';
    }
    return true;
}

std::string Carteira::serializar() const {
    std::ostringstream saida;
    for (const auto& t : _transacoes) {
        char tipo = (t->impacto() > 0) ? 'R' : 'D';
        saida << tipo << ';' << t->getData() << ';'
              << t->getDescricao() << ';'          
              << t->getCategoria() << ';'        
              << t->getCentavos() << '\n';        
    }
    return saida.str();                   
}

bool Carteira::carregarTexto(const std::string& texto) {
    std::istringstream entrada(texto);                   
    std::string linha;
    while (std::getline(entrada, linha)) {                   // 2) lê as linhas de qual fonte?
        if (linha.empty()) {
            continue;
        }
        std::istringstream campos(linha);
        std::string tipo, data, descricao, categoria, centavosTexto;
        std::getline(campos, tipo, ';');
        std::getline(campos, data, ';');
        std::getline(campos, descricao, ';');
        std::getline(campos, categoria, ';');
        std::getline(campos, centavosTexto);
        try {
            long long centavos = std::stoll(centavosTexto);
            if (tipo == "R") {
                adicionar(std::make_unique<Receita>(data, descricao, categoria, centavos));
            } else if (tipo == "D") {
                adicionar(std::make_unique<Despesa>(data, descricao, categoria, centavos));
            } else {
                return false;
            }
        } catch (const std::exception&) {
            return false;
        }
    }
    return true;
}