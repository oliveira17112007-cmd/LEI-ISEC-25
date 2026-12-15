#include "Transportador.h"
#include "Settings.h"

Transportador::Transportador(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::transportador_custo, linha, coluna) {
}

char Transportador::getSimbolo() const {
    if (direcao == 'c') return '^';
    if (direcao == 'b') return 'v';
    if (direcao == 'e') return '<';
    return '>';
}

std::string Transportador::getNome() const { return "Transportador"; }
