#ifndef DEPOSITOFERRO_H
#define DEPOSITOFERRO_H

#include "Deposito.h"

class DepositoFerro : public Deposito {
protected:
    Item* criaItem() const override;
    std::string getNomeMateria() const override;

public:
    char getSimbolo() const override;
    Terreno* duplica() const override;
};

#endif
