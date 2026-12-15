#include "ComandoRecupera.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoRecupera::getNome() const { return "recupera"; }
std::string ComandoRecupera::getSintaxe() const { return "recupera <nome>"; }

void ComandoRecupera::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    if (!simulador.recupera(parametros[0])) {
        std::cout << "Nao existe nenhuma copia com o nome " << parametros[0] << ".\n";
        return;
    }
    simulador.atualizaEcra();
    std::cout << "Copia " << parametros[0] << " recuperada (os engenheiros ficaram livres).\n";
}

std::string ComandoRecupera::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome da copia a recuperar (uma so palavra).",
        "repoe a fabrica como estava quando a copia foi gravada; os engenheiros sao recuperados mas ficam livres. A copia nao e eliminada.",
        "falta o nome, foram escritas palavras a mais, ou nao existe nenhuma copia com esse nome.",
        "recupera antes");
}
