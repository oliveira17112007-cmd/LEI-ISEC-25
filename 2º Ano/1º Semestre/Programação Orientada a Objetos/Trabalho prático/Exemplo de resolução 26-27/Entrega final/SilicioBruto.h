#ifndef SILICIOBRUTO_H
#define SILICIOBRUTO_H

#include "MateriaPrima.h"

class SilicioBruto : public MateriaPrima {
public:
    SilicioBruto();

    Item* duplica() const override;
    Item* refina() const override;
};

#endif
