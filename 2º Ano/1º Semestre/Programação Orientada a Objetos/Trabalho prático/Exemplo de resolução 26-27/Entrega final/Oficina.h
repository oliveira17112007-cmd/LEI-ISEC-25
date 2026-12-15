#ifndef OFICINA_H
#define OFICINA_H

#include "Maquina.h"

// Produz kits de habitat a partir da receita:
// 2 placas de ferro + 1 silicio puro + 1 agua -> 1 kit de habitat.
class Oficina : public Maquina {
private:
    int placasFerro;   // ingredientes ja recebidos
    int silicioPuro;
    int agua;
    bool aProduzir;
    bool aProduzirNoInicio;
    int progresso;
    int melhorias;

    bool receitaCompleta() const;
    int getDuracaoBase() const;

public:
    Oficina(char novaDirecao, int novaLinha, int novaColuna);

    Maquina* duplica() const override;
    std::string getNome() const override;
    char getSimbolo() const override;
    int getCusto() const override;
    bool recebeItem(Item* novoItem) override;
    void preparaInstante() override;
    void atua(Fabrica& fabrica) override;

    int getCustoMelhoria() const override;
    void melhora() override;
    std::string getConteudo() const override;
    std::string getDetalhes(const Fabrica& fabrica) const override;
};

#endif
