#ifndef CRATERA_H
#define CRATERA_H

#include "Terreno.h"

class Cratera : public Terreno {
public:
    char getSimbolo() const override;
    std::string getDescricao() const override;
    Terreno* duplica() const override;

    // Numa cratera nao pode ser colocado nada.
    bool aceitaMaquina() const override;
};

#endif
