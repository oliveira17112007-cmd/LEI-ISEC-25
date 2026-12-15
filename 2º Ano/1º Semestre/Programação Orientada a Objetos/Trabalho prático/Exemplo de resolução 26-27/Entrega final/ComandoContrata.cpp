#include "ComandoContrata.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoContrata::getNome() const { return "contrata"; }
std::string ComandoContrata::getSintaxe() const { return "contrata <nome>"; }

void ComandoContrata::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int id = 0;
    std::string erro;
    if (!simulador.getFabrica().contrataEngenheiro(parametros[0], id, erro)) {
        std::cout << "Contratacao impossivel: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
    std::cout << "Engenheiro " << id << " (" << parametros[0] << ") contratado.\n";
}

std::string ComandoContrata::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome do engenheiro, uma so palavra (pode repetir-se; o numero e gerado automaticamente).",
        "contrata um engenheiro, que fica livre, pagando o custo de contratacao; depois recebe um salario por instante.",
        "falta o nome, foram escritas palavras a mais, ou nao ha creditos suficientes.",
        "contrata joaquim");
}
