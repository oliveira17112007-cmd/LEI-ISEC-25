#ifndef REFINARIA_H
#define REFINARIA_H

#include "Maquina.h"

class Refinaria : public Maquina {
public:
    Refinaria(char direcao, int linha, int coluna);

    char getSimbolo() const override;
    std::string getNome() const override;
};

#endif
