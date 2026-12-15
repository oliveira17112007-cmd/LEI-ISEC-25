#include "ComandoAvanca.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoAvanca::getNome() const { return "avanca"; }
std::string ComandoAvanca::getSintaxe() const { return "avanca [n]"; }

void ComandoAvanca::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() > 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    // Sem parametro, avanca 1 instante.
    int numero = 1;
    if (parametros.size() == 1) {
        if (!lerInteiro(parametros[0], numero) || numero <= 0) {
            std::cout << "O numero de instantes tem de ser um inteiro positivo.\n";
            return;
        }
    }

    // Um instante de cada vez, mostrando o ecra no fim de cada um.
    for (int i = 0; i < numero; i++) {
        simulador.getFabrica().avancaInstante();
        simulador.atualizaEcra();
    }
}

std::string ComandoAvanca::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "[n] numero de instantes a avancar, inteiro positivo (opcional; por omissao 1).",
        "avanca n instantes, um de cada vez; em cada instante as maquinas atuam, sao pagos os salarios e o ecra e apresentado.",
        "n nao e um inteiro positivo ou foram escritos parametros a mais.",
        "avanca 10");
}
