#ifndef REFINARIA_H
#define REFINARIA_H

#include "Maquina.h"

// Transforma uma materia-prima no respetivo produto refinado.
class Refinaria : public Maquina {
private:
    bool aRefinar;  // true enquanto o item ainda e materia-prima
    int progresso;

public:
    Refinaria(char novaDirecao, int novaLinha, int novaColuna);

    Maquina* duplica() const override;
    std::string getNome() const override;
    char getSimbolo() const override;
    int getCusto() const override;
    bool recebeItem(Item* novoItem) override;
    void atua(Fabrica& fabrica) override;
    std::string getDetalhes(const Fabrica& fabrica) const override;
};

#endif
