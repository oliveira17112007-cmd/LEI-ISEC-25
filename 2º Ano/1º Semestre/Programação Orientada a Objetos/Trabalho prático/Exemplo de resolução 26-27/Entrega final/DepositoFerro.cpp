#include "DepositoFerro.h"
#include "MinerioFerro.h"

char DepositoFerro::getSimbolo() const { return '%'; }

Terreno* DepositoFerro::duplica() const { return new DepositoFerro(*this); }

Item* DepositoFerro::criaItem() const { return new MinerioFerro(); }

std::string DepositoFerro::getNomeMateria() const { return "ferro"; }
