#include "DepositoGelo.h"
#include "Gelo.h"

char DepositoGelo::getSimbolo() const { return '~'; }

Terreno* DepositoGelo::duplica() const { return new DepositoGelo(*this); }

Item* DepositoGelo::criaItem() const { return new Gelo(); }

std::string DepositoGelo::getNomeMateria() const { return "gelo"; }
