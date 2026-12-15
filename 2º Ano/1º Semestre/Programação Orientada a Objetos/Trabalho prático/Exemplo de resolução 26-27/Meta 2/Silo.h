#ifndef SILO_H
#define SILO_H

#include "Maquina.h"

class Silo : public Maquina {
private:
    struct NoItem {
        char item;
        NoItem* seguinte;
        NoItem(char valor);
    };

    NoItem* primeiro;
    NoItem* ultimo;
    int quantidade;
    int quantidadeNoInicio;
    int probabilidadePerda;

    void removePrimeiro();

protected:
    std::string getDetalhes() const override;

public:
    Silo(char direcao, int linha, int coluna);
    ~Silo();

    char getSimbolo() const override;
    std::string getNome() const override;
    bool recebeItem(char item) override;
    void preparaInstante() override;
    void atua(Fabrica& fabrica) override;
    std::string getResumoConteudo() const override;
    int getQuantidade() const;
};

#endif
