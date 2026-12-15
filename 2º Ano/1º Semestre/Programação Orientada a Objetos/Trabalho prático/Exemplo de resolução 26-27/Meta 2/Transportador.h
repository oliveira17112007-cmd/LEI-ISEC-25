#ifndef TRANSPORTADOR_H
#define TRANSPORTADOR_H

#include "Maquina.h"

class Transportador : public Maquina {
public:
    Transportador(char direcao, int linha, int coluna);

    char getSimbolo() const override;
    std::string getNome() const override;
};

#endif
