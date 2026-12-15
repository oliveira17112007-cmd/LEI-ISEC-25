#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Ecra.h"
#include "Fabrica.h"

#include <string>

class Simulador {
private:
    Ecra ecra;
    Fabrica fabrica;
    bool fabricaCriada;
    bool emExecucao;

    void processaLinha(const std::string& linha);

public:
    Simulador();

    void executar();
    bool criaFabrica(int linhas, int colunas);
    bool mostraTerreno(int linha, int coluna, const std::string& coordenada) const;
    bool temFabrica() const;
    void encerra();
};

#endif
