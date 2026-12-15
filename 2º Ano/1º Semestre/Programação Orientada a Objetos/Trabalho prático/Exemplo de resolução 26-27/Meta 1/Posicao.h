#ifndef POSICAO_H
#define POSICAO_H

#include "Terreno.h"

class Posicao {
private:
    Terreno terreno;

public:
    Posicao();
    explicit Posicao(const Terreno& terrenoInicial);

    const Terreno& getTerreno() const;
    void setTerreno(const Terreno& novoTerreno);
    char getSimbolo() const;
};

#endif
