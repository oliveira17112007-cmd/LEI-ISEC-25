#ifndef KITHABITAT_H
#define KITHABITAT_H

#include "Item.h"

// Produto final, fabricado na oficina.
class KitHabitat : public Item {
public:
    KitHabitat();

    Item* duplica() const override;
};

#endif
