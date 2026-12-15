#include "Terreno.h"

Terreno::~Terreno() {
}

bool Terreno::aceitaMaquina() const { return true; }

Item* Terreno::extrai() { return nullptr; }

bool Terreno::estaEsgotado() const { return false; }
