#include "Solo.h"

char Solo::getSimbolo() const { return ' '; }

std::string Solo::getDescricao() const { return "Solo"; }

Terreno* Solo::duplica() const { return new Solo(*this); }
