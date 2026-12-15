#ifndef PERFURADORA_H
#define PERFURADORA_H

#include "Maquina.h"

// Extrai materia-prima do deposito onde esta. Guarda no maximo 1 item.
class Perfuradora : public Maquina {
private:
    int probabilidadePerda;
    int progresso;  // instantes ja passados desde a ultima extracao

public:
    Perfuradora(char novaDirecao, int novaLinha, int novaColuna);

    Maquina* duplica() const override;
    std::string getNome() const override;
    char getSimbolo() const override;
    int getCusto() const override;
    void atua(Fabrica& fabrica) override;

    int getCustoMelhoria() const override;
    void melhora() override;
    std::string getDetalhes(const Fabrica& fabrica) const override;
};

#endif
