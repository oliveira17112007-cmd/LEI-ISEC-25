#ifndef LANCADOR_H
#define LANCADOR_H

#include "Maquina.h"

class Lancador : public Maquina {
public:
    Lancador(char direcao, int linha, int coluna);

    char getSimbolo() const override;
    std::string getNome() const override;
};

#endif
