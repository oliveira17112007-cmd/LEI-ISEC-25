#include "ComandoDespede.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoDespede::getNome() const { return "despede"; }
std::string ComandoDespede::getSintaxe() const { return "despede <id>"; }

void ComandoDespede::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int id = 0;
    if (!lerInteiro(parametros[0], id) || id <= 0) {
        std::cout << "O numero do engenheiro tem de ser um inteiro positivo.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().despedeEngenheiro(id, erro)) {
        std::cout << "Despedimento impossivel: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
    std::cout << "Engenheiro " << id << " enviado para a Terra.\n";
}

std::string ComandoDespede::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<id> numero do engenheiro (inteiro positivo).",
        "envia o engenheiro para a Terra: deixa de fazer parte da fabrica e de receber salario.",
        "o id nao e um inteiro positivo, nao existe nenhum engenheiro com esse numero, ou foram escritos parametros a mais.",
        "despede 2");
}
