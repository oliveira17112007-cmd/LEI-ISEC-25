#ifndef DEPOSITOGELO_H
#define DEPOSITOGELO_H

#include "Deposito.h"

class DepositoGelo : public Deposito {
protected:
    Item* criaItem() const override;
    std::string getNomeMateria() const override;

public:
    char getSimbolo() const override;
    Terreno* duplica() const override;
};

#endif
