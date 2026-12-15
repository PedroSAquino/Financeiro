#include "Carteira.hpp"
#include <utility>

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