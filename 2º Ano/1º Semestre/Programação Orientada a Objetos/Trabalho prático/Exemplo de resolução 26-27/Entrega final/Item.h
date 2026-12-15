#ifndef ITEM_H
#define ITEM_H

#include <string>

// Classe base abstrata de todas as coisas que circulam pela fabrica
// (materias-primas, produtos refinados e kits de habitat).
class Item {
private:
    std::string nome;
    char simbolo;
    int valor;

public:
    Item(const std::string& nomeItem, char simboloItem, int valorItem);
    virtual ~Item();

    std::string getNome() const;
    char getSimbolo() const;
    int getValor() const;

    // Cria uma copia do item (usada na copia profunda das maquinas).
    virtual Item* duplica() const = 0;

    // Por omissao um item nao e materia-prima e nao se transforma em nada.
    virtual bool eMateriaPrima() const;
    virtual Item* refina() const;
};

#endif
