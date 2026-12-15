#ifndef TERRENO_H
#define TERRENO_H

#include <string>

class Item;

// Classe base abstrata do terreno de uma posicao da fabrica.
// Cada tipo de terreno (solo, cratera, deposito) redefine o seu comportamento.
class Terreno {
public:
    virtual ~Terreno();

    virtual char getSimbolo() const = 0;
    virtual std::string getDescricao() const = 0;
    virtual Terreno* duplica() const = 0;

    // Por omissao pode ser colocada uma maquina e nao ha nada para extrair.
    virtual bool aceitaMaquina() const;
    virtual Item* extrai();
    virtual bool estaEsgotado() const;
};

#endif
