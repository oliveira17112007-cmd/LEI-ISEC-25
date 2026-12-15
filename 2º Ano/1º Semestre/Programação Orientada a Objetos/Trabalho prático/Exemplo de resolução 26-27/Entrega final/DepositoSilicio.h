#ifndef DEPOSITOSILICIO_H
#define DEPOSITOSILICIO_H

#include "Deposito.h"

class DepositoSilicio : public Deposito {
protected:
    Item* criaItem() const override;
    std::string getNomeMateria() const override;

public:
    char getSimbolo() const override;
    Terreno* duplica() const override;
};

#endif
