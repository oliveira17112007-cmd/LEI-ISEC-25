#ifndef TRANSPORTADOR_H
#define TRANSPORTADOR_H

#include "Maquina.h"

// Transporta 1 item de cada vez, na sua direcao de saida.
class Transportador : public Maquina {
public:
    Transportador(char novaDirecao, int novaLinha, int novaColuna);

    Maquina* duplica() const override;
    std::string getNome() const override;
    char getSimbolo() const override;
    int getCusto() const override;
    bool recebeItem(Item* novoItem) override;
    void atua(Fabrica& fabrica) override;
};

#endif
