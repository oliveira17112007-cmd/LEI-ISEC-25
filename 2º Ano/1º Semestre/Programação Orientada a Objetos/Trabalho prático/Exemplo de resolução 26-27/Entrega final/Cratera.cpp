#include "Cratera.h"

char Cratera::getSimbolo() const { return '#'; }

std::string Cratera::getDescricao() const { return "Cratera"; }

Terreno* Cratera::duplica() const { return new Cratera(*this); }

bool Cratera::aceitaMaquina() const { return false; }
