#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>

class Fabrica;
class Item;

// Classe base abstrata de todas as maquinas. Cada tipo de maquina e uma
// classe derivada que redefine o que e especifico do seu tipo.
class Maquina {
private:
    char direcao;
    int linha;
    int coluna;

protected:
    // Item que a maquina tem (a transportar, a transformar ou por entregar).
    // O Silo nao usa este membro: tem o seu proprio armazenamento.
    Item* item;

    // true se o item ja estava na maquina no inicio do instante. Serve para
    // que um item recebido neste instante so avance no instante seguinte.
    bool itemNoInicio;

    Maquina* getDestino(const Fabrica& fabrica) const;
    bool entregaNaSaida(Item* aEntregar, Fabrica& fabrica);
    int calculaDuracao(int duracaoBase, const Fabrica& fabrica) const;
    std::string getIdentificacao() const;

public:
    Maquina(char novaDirecao, int novaLinha, int novaColuna);
    Maquina(const Maquina& outra);
    Maquina& operator=(const Maquina& outra);
    virtual ~Maquina();

    char getDirecao() const;
    int getLinha() const;
    int getColuna() const;
    void setDirecao(char novaDirecao);
    std::string getNomeDirecao() const;
    std::string getPosicaoTexto() const;

    // Cada tipo de maquina tem obrigatoriamente de definir estas funcoes.
    virtual Maquina* duplica() const = 0;
    virtual std::string getNome() const = 0;
    virtual char getSimbolo() const = 0;
    virtual int getCusto() const = 0;
    virtual void atua(Fabrica& fabrica) = 0;

    // Comportamento por omissao (pode ser redefinido).
    virtual bool recebeItem(Item* novoItem);
    virtual void preparaInstante();
    virtual int getCustoMelhoria() const;
    virtual void melhora();
    virtual std::string getConteudo() const;
    virtual std::string getDetalhes(const Fabrica& fabrica) const;
};

#endif
