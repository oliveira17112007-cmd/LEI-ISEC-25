#include "ComandoAjuda.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoAjuda::getNome() const { return "ajuda"; }
std::string ComandoAjuda::getSintaxe() const { return "ajuda [comando]"; }
bool ComandoAjuda::precisaFabrica() const { return false; }

void ComandoAjuda::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() > 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    // Sem parametro mostra a lista; com o nome de um comando mostra a sua ajuda.
    if (parametros.empty()) {
        simulador.mostraAjuda("");
    } else {
        simulador.mostraAjuda(parametros[0]);
    }
}

std::string ComandoAjuda::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "[comando] nome de um comando (opcional).",
        "sem parametro, lista todos os comandos com a sintaxe resumida; com o nome de um comando, mostra a sua ajuda detalhada.",
        "o comando indicado nao existe ou foram escritos parametros a mais.",
        "ajuda compra");
}
