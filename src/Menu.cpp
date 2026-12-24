#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include "Menu.hpp"
#include "Entrada.hpp"
#include "Formatacao.hpp"
#include "Receita.hpp"
#include "Despesa.hpp"

Menu::Menu(Carteira& carteira, const std::string& arquivo) : _carteira(carteira), _arquivo(arquivo) {}

void Menu::mostrarOpcoes() const { 
  std::cout << "\n=== Minhas Financas ===" << std::endl;  
  std::cout << "1. Adicionar Receita" << std::endl;
  std::cout << "2. Adicionar Despesa" << std::endl;
  std::cout << "3. Listar lançamento" << std::endl;
  std::cout << "4. Remover lançamento" << std::endl;
  std::cout << "5. Resumo do mês" << std::endl;
  std::cout << "6. Buscar lançamento" << std::endl;
  std::cout << "7. Listar por mês" << std::endl;
  std::cout << "8. Editar lançamento" << std::endl;
  std::cout << "9. Exportar .csv" << std::endl;
  std::cout << "10.Backup" << std::endl;
  std::cout << "11.Restaurar backup" << std::endl;
  std::cout << "0. Sair" << std::endl;
  std::cout << "O que deseja fazer? ";
}

void Menu::listar() const {
    if (_carteira.transacoes().empty()) {
        std::cout << "Nenhum lancamento\n";
        return;
    }

    for (const auto& t : _carteira.transacoes()) {
        std::cout << t->getId() << " | "
                  << t->getData() << " | "
                  << t->getDescricao() << " | "
                  << formatarCentavos(t->impacto()) << "\n";
    }
}

void Menu::adicionar(bool ehReceita) {
    try {
        _carteira.adicionar(lerLancamento(ehReceita));
        if (!_carteira.salvar(_arquivo)) {
            std::cout << "Aviso: nao foi possivel salvar em " << _arquivo << "\n";
        }
        std::cout << "Lancamento adicionado!\n";
    } catch (const std::invalid_argument& erro) {
        std::cout << "Erro: " << erro.what() << "\n";
    }
}

void Menu::remover() {
    if (_carteira.transacoes().empty()) {
        std::cout << "Nenhum lancamento para remover\n";
        return;
    }
    listar();  
    std::cout << "Id do lancamento a remover: ";
    int id;
    std::cin >> id;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Entrada Inválida" << std:: endl;
        return;
    }
    std::cin.ignore(10000, '\n');
    if (_carteira.remover(id)) {     
        if(!_carteira.salvar(_arquivo)){
            std::cout << "Aviso: nao foi possivel salvar em " << _arquivo << "\n";
        }   
        std::cout << "Removido!\n";
    } else {
        std::cout << "Id nao encontrado\n";
    }
}

void Menu::resumo() const {
    std::string textoMes;
    std::cout << "Mes (MM/AAAA): ";
    std::getline(std::cin, textoMes);
    try {
        std::string mes = converterMes(textoMes);                  
        long long receitas  = _carteira.totalReceitas(mes);            
        long long despesas  = _carteira.totalDespesas(mes);             
        long long acumulado = _carteira.acumuladoAte(mes);             
        long long saldo     = _carteira.saldo();              
        std::cout << "Receitas:  " << formatarCentavos(receitas) << "\n";
        std::cout << "Despesas:  " << formatarCentavos(despesas) << "\n";
        std::cout << "Resultado do mês: " << formatarCentavos(receitas - despesas) << "\n";
        std::cout << "Acumulado ate o mês: " << formatarCentavos(acumulado) << "\n";
        std::cout << "Saldo atual: " << formatarCentavos(saldo) << "\n";
        auto porCategoria = _carteira.gastoPorCategoria(mes);          
        if (!porCategoria.empty()) {
            std::cout << "\nGastos por categoria:\n";
            for (const auto& par : porCategoria) {
                std::cout << "  " << par.first << ": "          
                << formatarCentavos(par.second) << "\n";   
    }
}
    } catch (const std::invalid_argument& erro) {
        std::cout << "Erro: " << erro.what() << "\n";
    }
}

void Menu::executar(){
  int opcao = -1;
  while(opcao != 0){
    mostrarOpcoes();
    std::cin >> opcao;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Entrada Inválida" << std::endl;
        continue;
    }
    std::cin.ignore(10000, '\n');   
    if(opcao == 1){
        adicionar(true);
    }
    else if(opcao == 2){
        adicionar(false);
    }
    else if(opcao == 3){
        listar();
    }
    else if(opcao == 4){
        remover();
    }
    else if(opcao == 5){
        resumo();
    }
    else if(opcao == 6){
        buscar();
    }
    else if(opcao == 7){
        listarPorMes();
    }
    else if(opcao == 8){
        editar();
    }
    else if(opcao == 9){
        exportar();
    }
    else if(opcao == 10){
        backup();
    }
    else if(opcao == 11){
        restaurar();
    }
    else if(opcao == 0){
        std::cout << "Até logo!" << std:: endl;
    }
    else {
        std::cout << "Opção inválida" << std::endl;
    }
  }
}

void Menu::buscar() const {
    std::string texto;
    std::cout << "Buscar por: ";
    std::getline(std::cin, texto);
    mostrarLista(_carteira.buscar(texto));
}

void Menu::mostrarLista(const std::vector<const Transacao*>& lista) const {
    if (lista.empty()) {
        std::cout << "Nenhum lancamento encontrado\n";
        return;
    }
    for (const Transacao* t : lista) {
        std::cout << t->getId() << " | " << t->getData() << " | "
                  << t->getDescricao() << " | "
                  << formatarCentavos(t->impacto()) << "\n";
    }
}

void Menu::listarPorMes() const{
 std::string textoMes;
 std::cout << "Mês(MM/AAAA): ";
 std::getline(std::cin, textoMes);
 try{
    std::string mes = converterMes(textoMes);
    mostrarLista(_carteira.filtrarPorMes(mes));
 } catch(const std::invalid_argument& erro) {
    std::cout << "Erro: " << erro.what() << std::endl;
 }
}

std::unique_ptr<Transacao> Menu::lerLancamento(bool ehReceita) const {
    std::string descricao, categoria, textoValor, textoData;
    std::cout << "Descricao: ";
    std::getline(std::cin, descricao);
    std::cout << "Categoria: ";
    std::getline(std::cin, categoria);
    std::cout << "Valor (ex: 180,50): ";
    std::getline(std::cin, textoValor);
    std::cout << "Data (DD/MM/AAAA): ";
    std::getline(std::cin, textoData);

    long long centavos = converterValor(textoValor);
    std::string data = converterData(textoData);

    if (ehReceita) {
        return std::make_unique<Receita>(data, descricao, categoria, centavos);
    }
    return std::make_unique<Despesa>(data, descricao, categoria, centavos);
}

void Menu::editar(){
    if(_carteira.transacoes().empty()){
        std::cout << "Nenhum lançamento para editar!" << std::endl;
        return;
    }
    listar();
    std::cout << "ID do lançamento: " << std::endl;
    int id;
    std::cin >> id;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Entrada inválida! " << std::endl;
        return;
    }
    std::cin.ignore(1000,'\n');
    std::cout << "Tipo (1 = Receita, 2 = Despesa): ";
    int tipo;
    std::cin >> tipo;
    if(std::cin.fail() || (tipo != 1 && tipo != 2)){
      std::cin.clear();
      std::cin.ignore(1000,'\n');
      std::cout << "Entrada inválida! " << std::endl;
      return;
    }
    std::cin.ignore(1000,'\n');
    try {
      auto nova = lerLancamento(tipo == 1);
      if(_carteira.editar(id, std::move(nova))){
        if(!_carteira.salvar(_arquivo)){
            std::cout << "Aviso: não foi possível salvar em " << _arquivo << "\n";
        }
        std::cout << "Lançamento editado!" << std::endl;    
      }  else{
        std::cout << "ID não encontrado!" << std::endl;
      }
    } catch(const std::invalid_argument& erro){
        std::cout << "Erro: " << erro.what() << std::endl;
    }
}

void Menu::exportar() const {
    std::string nome;
    std::cout << "Nome do arquivo (ex: lancamentos.csv): ";
    std::getline(std::cin, nome);
    if (nome.empty() || nome == _arquivo) {
        std::cout << "Nome invalido\n";
        return;
    }
    if (nome.size() < 4 || nome.substr(nome.size() - 4) != ".csv") {
        nome += ".csv";
    }
    if (_carteira.exportarCsv(nome)) {
        std::cout << "Exportado com sucesso para " << nome << "\n";
    } else {
        std::cout << "Nao foi possivel criar " << nome << "\n";
    }
}

void Menu::backup() const {
    std::string nome;
    std::cout << "Nome do backup (ex: copia1): ";
    std::getline (std::cin, nome);
    if(nome.empty() || nome == _arquivo){
        std::cout << "Nome inválido!" << std::endl;
        return;
    }
    if(nome.size() < 4 || nome.substr(nome.size() - 4) != ".bak"){
        nome += ".bak";
    }
    if(_carteira.salvar(nome)){
        std::cout << "Backup realizado com sucesso para " << nome << std::endl;
    } else {
        std::cout << "Não foi possível criar " << nome << std::endl;
    }
}

void Menu::restaurar() {
    std::string nome;
    std::cout << "Nome do backup (ex:copia1): ";
    std::getline(std::cin, nome);
    if(nome.empty()){
        std::cout << "Nome inválido!" << std::endl;
        return;
    }
    if(nome.size() < 4 || nome.substr(nome.size() - 4) != ".bak"){
        nome += ".bak";
    }
    Carteira temporaria;
    if(!temporaria.carregar(nome)){
        std::cout << "Não foi possível ler " << nome << ". Nada foi alterado \n";
        return;
    }
    std::cout << "Isso substitui os dados por: " << temporaria.transacoes().size()
              << " lançamentos. Deseja continuar? (S/N)";
    std::string resposta;
    std::getline(std::cin, resposta);
    if(resposta != "s" && resposta != "S"){
        std::cout << "Cancelado \n";
        return;
    }
    _carteira = std::move(temporaria);
    if(!_carteira.salvar(_arquivo)){
        std::cout << "Aviso: Não foi possível salvar em " << _arquivo << std::endl;
    }
    std::cout << "Backup restaurado!" << std::endl;
}