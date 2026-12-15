#include "Lancador.h"
#include "Settings.h"

Lancador::Lancador(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::lancador_custo, linha, coluna) {
}

char Lancador::getSimbolo() const { return 'L'; }

std::string Lancador::getNome() const { return "Lancador"; }
