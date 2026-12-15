#include "ComandoLPosicao.h"

#include "Simulador.h"

#include <iostream>
#include <sstream>
#include <string>

bool ComandoLPosicao::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string coordenada;
    std::string extra;

    if (!(entrada >> coordenada) || coordenada.size() != 2 || (entrada >> extra)) {
        std::cout << "Sintaxe: lposicao <lc> (exemplo: lposicao ce)\n";
        return false;
    }

    if (coordenada[0] < 'a' || coordenada[0] > 'z' ||
        coordenada[1] < 'a' || coordenada[1] > 'z') {
        std::cout << "A coordenada deve usar duas letras minusculas.\n";
        return false;
    }

    const int linha = coordenada[0] - 'a';
    const int coluna = coordenada[1] - 'a';

    return simulador.mostraTerreno(linha, coluna, coordenada);
}
