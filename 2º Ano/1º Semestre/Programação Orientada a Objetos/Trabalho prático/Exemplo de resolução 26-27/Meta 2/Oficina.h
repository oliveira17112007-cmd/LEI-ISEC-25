#ifndef OFICINA_H
#define OFICINA_H

#include "Maquina.h"

class Oficina : public Maquina {
public:
    Oficina(char direcao, int linha, int coluna);

    char getSimbolo() const override;
    std::string getNome() const override;
};

#endif
