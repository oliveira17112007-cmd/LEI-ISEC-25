#ifndef PERFURADORA_H
#define PERFURADORA_H

#include "Maquina.h"

class Perfuradora : public Maquina {
public:
    Perfuradora(char direcao, int linha, int coluna);

    char getSimbolo() const override;
    std::string getNome() const override;
};

#endif
