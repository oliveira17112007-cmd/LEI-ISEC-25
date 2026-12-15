#ifndef ECRA_H
#define ECRA_H

#include "Settings.h"

#include <string>

class Ecra {
private:
    char buffer[Settings::ecra_max_linhas][Settings::ecra_max_colunas];
    int linhas;
    int colunas;
    int cursorLinha;
    int cursorColuna;

public:
    Ecra(int numeroLinhas, int numeroColunas);

    void limpa();
    void posicionaCursor(int linha, int coluna);

    void escreve(char caractere);
    void escreve(const std::string& texto);
    void escreve(int linha, int coluna, char caractere);
    void escreve(int linha, int coluna, const std::string& texto);

    void moldura(int linha, int coluna, int altura, int largura);
    void mostra() const;
};

#endif
