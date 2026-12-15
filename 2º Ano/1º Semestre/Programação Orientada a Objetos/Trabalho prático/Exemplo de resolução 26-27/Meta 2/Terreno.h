#ifndef TERRENO_H
#define TERRENO_H

#include <string>

enum class TipoTerreno {
    Solo,
    Cratera,
    DepositoFerro,
    DepositoSilicio,
    DepositoGelo
};

class Terreno {
private:
    TipoTerreno tipo;
    int quantidade;

public:
    Terreno();
    Terreno(TipoTerreno tipoTerreno, int quantidadeInicial);

    TipoTerreno getTipo() const;
    int getQuantidade() const;
    char getSimbolo() const;
    std::string getDescricao() const;
};

#endif
