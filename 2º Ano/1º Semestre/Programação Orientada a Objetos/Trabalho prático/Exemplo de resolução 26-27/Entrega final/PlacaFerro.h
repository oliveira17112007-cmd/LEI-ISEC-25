#ifndef PLACAFERRO_H
#define PLACAFERRO_H

#include "ProdutoRefinado.h"

class PlacaFerro : public ProdutoRefinado {
public:
    PlacaFerro();

    Item* duplica() const override;
};

#endif
