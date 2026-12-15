#include "ComandoFabrica.h"

#include "Simulador.h"

#include <iostream>
#include <sstream>
#include <string>

bool ComandoFabrica::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    int linhas = 0;
    int colunas = 0;
    std::string extra;

    if (!(entrada >> linhas >> colunas) || (entrada >> extra)) {
        std::cout << "Sintaxe: fabrica <numero-linhas> <numero-colunas>\n";
        return false;
    }

    return simulador.criaFabrica(linhas, colunas);
}
