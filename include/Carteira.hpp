#ifndef CARTEIRA_HPP
#define CARTEIRA_HPP
#include <vector>
#include <memory>
#include <string>
#include <map>
#include "Transacao.hpp"


class Carteira {
 private:
    int _proximoId;
    std::vector<std::unique_ptr<Transacao>> _transacoes;
 public:
    Carteira();
    void adicionar(std::unique_ptr<Transacao> transacao);
    bool remover(int id);
    long long saldo() const;
    long long totalReceitas(const std::string& mes) const;
    long long totalDespesas(const std::string& mes) const;
    long long acumuladoAte(const std::string& mes) const;
    const std::vector<std::unique_ptr<Transacao>>& transacoes() const;
    std::vector<const Transacao*> buscar(const std::string& texto) const;
    std::vector<const Transacao*> filtrarPorMes(const std::string& mes) const;
    bool salvar(const std::string& caminho) const;
    bool carregar(const std::string& caminho);
    std::map<std::string, long long> gastoPorCategoria(const std::string& mes) const;
    bool editar(int id, std::unique_ptr<Transacao> nova);
    bool exportarCsv(const std::string& caminho) const;
    std::string serializar() const;
    bool carregarTexto(const std::string& texto); 
    std::string csv() const;
};


#endif