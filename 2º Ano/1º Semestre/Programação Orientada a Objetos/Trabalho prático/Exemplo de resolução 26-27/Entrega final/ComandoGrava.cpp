#include "ComandoGrava.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoGrava::getNome() const { return "grava"; }
std::string ComandoGrava::getSintaxe() const { return "grava <nome>"; }

void ComandoGrava::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    if (simulador.grava(parametros[0])) {
        std::cout << "Copia " << parametros[0] << " substituida pela fabrica atual.\n";
    } else {
        std::cout << "Copia " << parametros[0] << " gravada.\n";
    }
}

std::string ComandoGrava::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome a associar a copia (uma so palavra).",
        "guarda em memoria uma copia da fabrica (terreno, maquinas e itens, creditos, instante, engenheiros) com o nome indicado. A associacao engenheiros-maquinas nao e guardada. Se ja existir uma copia com o mesmo nome, e substituida.",
        "falta o nome ou foram escritas palavras a mais.",
        "grava antes");
}
