#include "ComandoFim.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoFim::getNome() const { return "fim"; }
std::string ComandoFim::getSintaxe() const { return "fim"; }
bool ComandoFim::precisaFabrica() const { return false; }

void ComandoFim::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (!parametros.empty()) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }
    simulador.encerra();
}

std::string ComandoFim::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "nao tem parametros.",
        "encerra o programa, libertando todos os recursos utilizados.",
        "foram escritos parametros.",
        "fim");
}
