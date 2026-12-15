#include "Posicao.h"

Posicao::Posicao() : terreno() {
}

Posicao::Posicao(const Terreno& terrenoInicial) : terreno(terrenoInicial) {
}

const Terreno& Posicao::getTerreno() const {
    return terreno;
}

void Posicao::setTerreno(const Terreno& novoTerreno) {
    terreno = novoTerreno;
}

char Posicao::getSimbolo() const {
    return terreno.getSimbolo();
}
