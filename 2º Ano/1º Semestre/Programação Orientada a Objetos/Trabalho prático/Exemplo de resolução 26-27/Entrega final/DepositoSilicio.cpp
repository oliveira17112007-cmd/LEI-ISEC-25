#include "DepositoSilicio.h"
#include "SilicioBruto.h"

char DepositoSilicio::getSimbolo() const { return '$'; }

Terreno* DepositoSilicio::duplica() const { return new DepositoSilicio(*this); }

Item* DepositoSilicio::criaItem() const { return new SilicioBruto(); }

std::string DepositoSilicio::getNomeMateria() const { return "silicio"; }
