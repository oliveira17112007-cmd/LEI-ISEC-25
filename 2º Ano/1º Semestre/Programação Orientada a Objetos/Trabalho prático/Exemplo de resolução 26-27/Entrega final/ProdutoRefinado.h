#ifndef PRODUTOREFINADO_H
#define PRODUTOREFINADO_H

#include "Item.h"

// Produto refinado: resulta da transformacao de uma materia-prima numa refinaria.
class ProdutoRefinado : public Item {
public:
    ProdutoRefinado(const std::string& nomeItem, char simboloItem, int valorItem);
};

#endif
