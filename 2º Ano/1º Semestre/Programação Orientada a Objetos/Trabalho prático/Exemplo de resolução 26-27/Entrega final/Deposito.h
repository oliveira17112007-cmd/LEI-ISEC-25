#ifndef DEPOSITO_H
#define DEPOSITO_H

#include "Terreno.h"

// Deposito com uma quantidade finita de uma materia-prima.
// Cada tipo de deposito sabe que materia-prima cria (criaItem).
class Deposito : public Terreno {
private:
    int quantidade;

protected:
    virtual Item* criaItem() const = 0;
    virtual std::string getNomeMateria() const = 0;

public:
    Deposito();

    std::string getDescricao() const override;
    Item* extrai() override;
    bool estaEsgotado() const override;
};

#endif
