#include "Perfuradora.h"
#include "Settings.h"

Perfuradora::Perfuradora(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::perfuradora_custo, linha, coluna) {
}

char Perfuradora::getSimbolo() const { return 'P'; }

std::string Perfuradora::getNome() const { return "Perfuradora"; }
