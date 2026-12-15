#include "Oficina.h"
#include "Settings.h"

Oficina::Oficina(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::oficina_custo, linha, coluna) {
}

char Oficina::getSimbolo() const { return 'O'; }

std::string Oficina::getNome() const { return "Oficina"; }
