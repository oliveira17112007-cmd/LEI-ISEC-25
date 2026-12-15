#ifndef AGUA_H
#define AGUA_H

#include "ProdutoRefinado.h"

class Agua : public ProdutoRefinado {
public:
    Agua();

    Item* duplica() const override;
};

#endif
