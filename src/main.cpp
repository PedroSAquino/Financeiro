#include <iostream>

int main() {
    int opcao = -1;
    while (opcao != 0) {
        std::cout << """=== Minhas Financas ===" << std::endl;
        std::cout << "1. Adicionar receita" << std::endl;
        std::cout << "2. Adicionar despesa" << std::endl;
        std::cout << "3. Listar lancamentos" << std::endl;
        std::cout << "4. Remover lancamento" << std::endl;
        std::cout << "5. Resumo do mes" << std::endl;
        std::cout << "0. Sair" << std::endl;
        std::cout << "Escolha";
        std::cin >> opcao;

        if (std::cin.fail()) {
            std::cin.clear();              // limpa o estado de erro
            std::cin.ignore(10000, '\n');  // descarta o que sobrou na linha
            std::cout << "Entrada invalida\n";
            continue;                      // volta ao início do laço
        }

        if (opcao == 1) {
            std::cout << "Receita: em construcao\n";
        } else if (opcao == 2) {
            std::cout << "Despesa: em construcao\n";
        } else if (opcao == 3) {
            std::cout << "Listar: em construcao\n";
        } else if (opcao == 4) {
            std::cout << "Remover: em construcao\n";
        } else if (opcao == 5) {
            std::cout << "Resumo: em construcao\n";
        } else if (opcao == 0) {
            std::cout << "Ate logo!\n";
        } else {
            std::cout << "Opcao invalida\n";
        }
    }
}