#ifndef FABRICA_H
#define FABRICA_H

#include "Ecra.h"
#include "Posicao.h"
#include "Settings.h"

#include <string>

class Fabrica {
private:
    Posicao posicoes[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    int linhas;
    int colunas;
    int creditos;
    int instante;

public:
    Fabrica();

    bool criaAleatoria(int numeroLinhas, int numeroColunas);
    void desenha(Ecra& ecra) const;
    bool consultaTerreno(int linha, int coluna, std::string& descricao) const;

    int getLinhas() const;
    int getColunas() const;
    int getCreditos() const;
    int getInstante() const;
};

#endif
