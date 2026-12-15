#ifndef SILICIOPURO_H
#define SILICIOPURO_H

#include "ProdutoRefinado.h"

class SilicioPuro : public ProdutoRefinado {
public:
    SilicioPuro();

    Item* duplica() const override;
};

#endif
