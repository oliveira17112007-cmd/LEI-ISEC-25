#include "ComandoFabrica.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoFabrica::getNome() const { return "fabrica"; }
std::string ComandoFabrica::getSintaxe() const { return "fabrica <nl> <nc>"; }
bool ComandoFabrica::precisaFabrica() const { return false; }

void ComandoFabrica::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 2) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int linhas = 0;
    int colunas = 0;
    if (!lerInteiro(parametros[0], linhas) || !lerInteiro(parametros[1], colunas)) {
        std::cout << "O numero de linhas e de colunas tem de ser inteiro.\n";
        return;
    }
    if (linhas < 1 || linhas > Settings::fabrica_max_linhas ||
        colunas < 1 || colunas > Settings::fabrica_max_colunas) {
        std::cout << "As dimensoes tem de estar entre 1 e " << Settings::fabrica_max_linhas << ".\n";
        return;
    }
    if (simulador.temFabrica()) {
        std::cout << "A fabrica ja foi criada.\n";
        return;
    }

    Fabrica& fabrica = simulador.getFabrica();
    fabrica.criaAleatoria(linhas, colunas);
    simulador.atualizaEcra();

    if (fabrica.getTerrenosNaoColocados() > 0) {
        std::cout << "Aviso: a fabrica e pequena e nao couberam " << fabrica.getTerrenosNaoColocados()
                  << " crateras/depositos.\n";
    }
}

std::string ComandoFabrica::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nl> numero de linhas e <nc> numero de colunas, inteiros entre 1 e " +
            std::to_string(Settings::fabrica_max_linhas) + ".",
        "cria a fabrica com as dimensoes indicadas e coloca crateras e depositos em posicoes aleatorias, nas quantidades definidas em Settings.",
        "faltam parametros, os valores nao sao inteiros ou estao fora dos limites, ou a fabrica ja foi criada (por fabrica ou carrega).",
        "fabrica 12 20");
}
