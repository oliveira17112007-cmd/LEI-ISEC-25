#ifndef POSICAO_H
#define POSICAO_H

#include "Terreno.h"

class Maquina;

class Posicao {
private:
    Terreno terreno;
    Maquina* maquina;

public:
    Posicao();
    explicit Posicao(const Terreno& terrenoInicial);

    const Terreno& getTerreno() const;
    void setTerreno(const Terreno& novoTerreno);
    char getSimbolo() const;
    Maquina* getMaquina() const;
    void setMaquina(Maquina* novaMaquina);
};

#endif
