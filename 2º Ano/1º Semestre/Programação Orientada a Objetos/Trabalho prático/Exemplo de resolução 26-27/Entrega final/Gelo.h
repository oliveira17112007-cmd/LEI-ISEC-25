#ifndef GELO_H
#define GELO_H

#include "MateriaPrima.h"

class Gelo : public MateriaPrima {
public:
    Gelo();

    Item* duplica() const override;
    Item* refina() const override;
};

#endif
