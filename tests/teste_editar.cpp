#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"
#include "Formatacao.hpp"

int main() {
    Carteira c;
    c.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    c.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18050));

    bool ok = c.editar(2, std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 20000));
    std::cout << "Editou: " << ok << "\n";                                         // esperado: 1
    std::cout << "Saldo: " << formatarCentavos(c.saldo()) << "\n";                 // esperado: 2800,00
    std::cout << "Editou id 99: " << c.editar(99, std::make_unique<Despesa>("2026-12-08", "X", "Y", 100)) << "\n";   // esperado: 0
    std::cout << "Lancamentos: " << c.transacoes().size() << "\n";                 // esperado: 2
    return 0;
}