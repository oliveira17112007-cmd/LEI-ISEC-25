#ifndef MATERIAPRIMA_H
#define MATERIAPRIMA_H

#include "Item.h"

// Materia-prima: e extraida dos depositos e cada uma sabe em que se transforma.
class MateriaPrima : public Item {
public:
    MateriaPrima(const std::string& nomeItem, char simboloItem, int valorItem);

    bool eMateriaPrima() const override;
};

#endif
