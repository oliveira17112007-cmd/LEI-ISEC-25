#ifndef LANCADOR_H
#define LANCADOR_H

#include "Maquina.h"

// Envia itens para a Terra, o que rende creditos. A direcao de saida e irrelevante.
class Lancador : public Maquina {
private:
    int probabilidadePerda;
    int instantesDesdeLancamento;  // usado para a recarga entre lancamentos

public:
    Lancador(char novaDirecao, int novaLinha, int novaColuna);

    Maquina* duplica() const override;
    std::string getNome() const override;
    char getSimbolo() const override;
    int getCusto() const override;
    bool recebeItem(Item* novoItem) override;
    void atua(Fabrica& fabrica) override;

    int getCustoMelhoria() const override;
    void melhora() override;
    std::string getDetalhes(const Fabrica& fabrica) const override;
};

#endif
