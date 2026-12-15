#ifndef MINERIOFERRO_H
#define MINERIOFERRO_H

#include "MateriaPrima.h"

class MinerioFerro : public MateriaPrima {
public:
    MinerioFerro();

    Item* duplica() const override;
    Item* refina() const override;
};

#endif
