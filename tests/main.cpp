#include <iostream>
#include <stdexcept>
#include "Carteira.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"
#include "Formatacao.hpp"

//Teste envio notebook

void listar(const Carteira& carteira) {
    for (const auto& t : carteira.transacoes()) {
        std::cout << t->getId() << " | " << t->getData() << " | "
                  << t->getDescricao() << " | "
                  << formatarCentavos(t->impacto()) << "\n";
    }
}

void testarData(const std::string& data) {
    try {
        Receita r(data, "Teste", "Outros", 1000);
        std::cout << "[" << data << "] aceita\n";
    } catch (const std::invalid_argument& erro) {
        std::cout << "[" << data << "] erro: " << erro.what() << "\n";
    }
}

int main() {
    std::cout << "=== Formatacao ===\n";
    std::cout << formatarCentavos(5000) << "\n";
    std::cout << formatarCentavos(18050) << "\n";
    std::cout << formatarCentavos(9) << "\n";
    std::cout << formatarCentavos(-18000) << "\n";
    std::cout << formatarCentavos(0) << "\n";

    Carteira carteira;
    carteira.adicionar(std::make_unique<Receita>("2026-11-20", "Freelance", "Renda", 20000));
    carteira.adicionar(std::make_unique<Receita>("2026-12-05", "Bolsa", "Renda", 70000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-08", "Mercado", "Alimentacao", 18000));
    carteira.adicionar(std::make_unique<Despesa>("2026-12-10", "Onibus", "Transporte", 5000));
    carteira.adicionar(std::make_unique<Despesa>("2026-11-25", "Cinema", "Lazer", 4000));

    std::cout << "\n=== Listagem inicial ===\n";
    listar(carteira);

    std::cout << "\n=== Totais ===\n";
    std::cout << "Saldo: " << formatarCentavos(carteira.saldo()) << "\n";
    std::cout << "Receitas 2026-12: " << formatarCentavos(carteira.totalReceitas("2026-12")) << "\n";
    std::cout << "Despesas 2026-12: " << formatarCentavos(carteira.totalDespesas("2026-12")) << "\n";
    std::cout << "Receitas 2026-11: " << formatarCentavos(carteira.totalReceitas("2026-11")) << "\n";
    std::cout << "Despesas 2026-11: " << formatarCentavos(carteira.totalDespesas("2026-11")) << "\n";
    std::cout << "Receitas 2026-10: " << formatarCentavos(carteira.totalReceitas("2026-10")) << "\n";
    std::cout << "Acumulado ate 2026-10: " << formatarCentavos(carteira.acumuladoAte("2026-10")) << "\n";
    std::cout << "Acumulado ate 2026-11: " << formatarCentavos(carteira.acumuladoAte("2026-11")) << "\n";
    std::cout << "Acumulado ate 2026-12: " << formatarCentavos(carteira.acumuladoAte("2026-12")) << "\n";

    std::cout << "\n=== Remocao ===\n";
    std::cout << "Remover 3: " << carteira.remover(3) << "\n";
    std::cout << "Remover 99: " << carteira.remover(99) << "\n";
    std::cout << "Saldo: " << formatarCentavos(carteira.saldo()) << "\n";
    std::cout << "Despesas 2026-12: " << formatarCentavos(carteira.totalDespesas("2026-12")) << "\n";
    std::cout << "Acumulado ate 2026-12: " << formatarCentavos(carteira.acumuladoAte("2026-12")) << "\n";
    listar(carteira);

    std::cout << "\n=== Validacoes ===\n";
    testarData("2026-12-08");
    testarData("2026-12-8");
    testarData("08/12/2026");
    testarData("abcd-ef-gh");
    testarData("");

    try {
        Despesa d("2026-12-08", "Teste", "Outros", 0);
    } catch (const std::invalid_argument& erro) {
        std::cout << "Valor zero: " << erro.what() << "\n";
    }

    try {
        Despesa d("2026-12-08", "", "Outros", 500);
    } catch (const std::invalid_argument& erro) {
        std::cout << "Descricao vazia: " << erro.what() << "\n";
    }

    return 0;
}