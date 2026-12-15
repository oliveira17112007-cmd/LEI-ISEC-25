#include "Refinaria.h"
#include "Settings.h"

Refinaria::Refinaria(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::refinaria_custo, linha, coluna) {
}

char Refinaria::getSimbolo() const { return 'R'; }

std::string Refinaria::getNome() const { return "Refinaria"; }
