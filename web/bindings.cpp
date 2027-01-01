#include <emscripten/bind.h>
#include "Api.hpp"

using namespace emscripten;

EMSCRIPTEN_BINDINGS(financeiro) {
    class_<Api>("Api")                             
        .constructor<>()
        .function("adicionar", &Api::adicionar)
        .function("editar", &Api::editar)              
        .function("remover", &Api::remover)
        .function("saldo", &Api::saldo)
        .function("listarJson", &Api::listarJson)
        .function("resumoJson", &Api::resumoJson)
        .function("buscarJson", &Api::buscarJson)
        .function("filtrarJson", &Api::filtrarJson)
        .function("exportarDados", &Api::exportarDados)
        .function("importarDados", &Api::importarDados)
        .function("exportarCsv", &Api::exportarCsv)
        .function("adicionarConta", &Api::adicionarConta)
        .function("removerConta", &Api::removerConta)
        .function("marcarConta", &Api::marcarConta)
        .function("contasJson", &Api::contasJson)
        .function("exportarContas", &Api::exportarContas)
        .function("importarContas", &Api::importarContas)
        .function("adicionarMeta", &Api::adicionarMeta)
        .function("depositarMeta", &Api::depositarMeta)
        .function("metasJson", &Api::metasJson)
        .function("exportarMetas", &Api::exportarMetas)
        .function("importarMetas", &Api::importarMetas)
        .function("removerMeta", &Api::removerMeta);

}