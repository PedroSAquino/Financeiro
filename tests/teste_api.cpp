#include <iostream>
#include "Api.hpp"

int main() {
    Api api;
    std::cout << "[" << api.adicionar(true, "Salario", "Trabalho", "3000,00", "05/12/2026") << "]\n";
    std::cout << "[" << api.adicionar(false, "Mercado", "Alimentacao", "abc", "08/12/2026") << "]\n";
    std::cout << "[" << api.adicionar(false, "Mercado", "Alimentacao", "180,50", "08/12/2026") << "]\n";
    std::cout << api.saldo() << "\n";
    std::cout << api.listarJson() << "\n";
    std::cout << "[" << api.remover(1) << "]\n";     
    std::cout << "[" << api.remover(99) << "]\n";    
    std::cout << api.listarJson() << "\n"; 
    std::cout << "[" << api.editar(2, false, "Mercado", "Alimentacao", "200,00", "08/12/2026") << "]\n";   // esperado: []
    std::cout << "[" << api.editar(99, false, "X", "Y", "10,00", "08/12/2026") << "]\n";                 // esperado: [Id nao encontrado]
    std::cout << "[" << api.editar(2, false, "Mercado", "Alimentacao", "abc", "08/12/2026") << "]\n";    // esperado: [Digite o valor no formato: 180,50]
    std::cout << api.listarJson() << "\n";   
    
    Api b;
    b.adicionar(true, "Bonus", "Trabalho", "100,00", "10/11/2026");
    b.adicionar(true, "Salario", "Trabalho", "3000,00", "05/12/2026");
    b.adicionar(false, "Mercado", "Alimentacao", "180,50", "08/12/2026");
    b.adicionar(false, "Aluguel", "Moradia", "1500,00", "10/12/2026");
    std::cout << b.resumoJson("12/2026") << "\n";
    std::cout << b.resumoJson("abc") << "\n";
    std::cout << b.buscarJson("merc") << "\n";
    std::cout << b.buscarJson("xyz") << "\n";
    std::cout << b.filtrarJson("11/2026") << "\n";
    std::cout << b.filtrarJson("abc") << "\n"; 
    
    Api c;
    c.adicionar(true, "Salario", "Trabalho", "3000,00", "05/12/2026");
    c.adicionar(false, "Mercado", "Alimentacao", "180,50", "08/12/2026");
    std::string dados = c.exportarDados();
    std::cout << c.exportarCsv();
    std::cout << dados;

    Api d;
    std::cout << "[" << d.importarDados(dados) << "]\n";      
    std::cout << d.saldo() << "\n";                             
    std::cout << "[" << d.importarDados("X;2026-12-05;A;B;100\n") << "]\n";   
    std::cout << d.saldo() << "\n";                             
    return 0;
}