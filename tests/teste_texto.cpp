#include <iostream>
#include <memory>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"
#include "Formatacao.hpp"

int main() {
    Carteira a;
    a.adicionar(std::make_unique<Receita>("2026-12-05", "Salario", "Trabalho", 300000));
    a.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18050));

    Carteira b;
    bool ok = b.carregarTexto(a.serializar());
    std::cout << "Carregou: " << ok << "\n";                                        // esperado: 1
    std::cout << "Lancamentos: " << b.transacoes().size() << "\n";                  // esperado: 2
    std::cout << "Saldo: " << formatarCentavos(b.saldo()) << "\n";                  // esperado: 2819,50
    std::cout << "Igual: " << (a.serializar() == b.serializar()) << "\n";           // esperado: 1

    Carteira c;
    std::cout << "Texto ruim: " << c.carregarTexto("X;2026-12-05;A;B;100\n") << "\n";   // esperado: 0
    return 0;
}