#ifndef SOLO_H
#define SOLO_H

#include "Terreno.h"

class Solo : public Terreno {
public:
    char getSimbolo() const override;
    std::string getDescricao() const override;
    Terreno* duplica() const override;
};

#endif
