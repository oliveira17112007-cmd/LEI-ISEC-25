#ifndef SILO_H
#define SILO_H

#include "Maquina.h"

// Guarda itens de qualquer tipo, sem limite de capacidade.
// Os itens ficam num array dinamico com o tamanho exato do numero de itens
// (sem colecoes da biblioteca standard). itens[0] e o item mais antigo.
class Silo : public Maquina {
private:
    Item** itens;
    int quantidade;
    int quantidadeNoInicio;
    int probabilidadePerda;

    void adicionaNoFim(Item* novoItem);
    Item* retiraPrimeiro();
    void copiaItens(const Silo& outro);
    void libertaItens();

public:
    Silo(char novaDirecao, int novaLinha, int novaColuna);
    Silo(const Silo& outro);
    Silo& operator=(const Silo& outro);
    ~Silo() override;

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
