#include "Posicao.h"
#include "Maquina.h"

Posicao::Posicao() : terreno(), maquina(nullptr) { }
Posicao::Posicao(const Terreno& terrenoInicial) : terreno(terrenoInicial), maquina(nullptr) { }
const Terreno& Posicao::getTerreno() const { return terreno; }
void Posicao::setTerreno(const Terreno& novoTerreno) { terreno = novoTerreno; }
Maquina* Posicao::getMaquina() const { return maquina; }
void Posicao::setMaquina(Maquina* novaMaquina) { maquina = novaMaquina; }

char Posicao::getSimbolo() const {
    if (maquina != nullptr) return maquina->getSimbolo();
    return terreno.getSimbolo();
}
