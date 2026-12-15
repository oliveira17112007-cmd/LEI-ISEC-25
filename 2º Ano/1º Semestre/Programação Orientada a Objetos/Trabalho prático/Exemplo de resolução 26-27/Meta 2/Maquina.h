#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>

class Fabrica;

// Classe base abstrata de todas as maquinas. Cada tipo de maquina e uma
// classe derivada que redefine o que for especifico do seu tipo.
class Maquina {
protected:
    char direcao;
    int custo;
    int linha;
    int coluna;

    // Informacao adicional (configuracao, estado) a acrescentar na descricao.
    // Cada linha adicional deve comecar por '\n'.
    virtual std::string getDetalhes() const;

public:
    Maquina(char direcao, int custo, int linha, int coluna);
    virtual ~Maquina();

    char getDirecao() const;
    int getCusto() const;
    int getLinha() const;
    int getColuna() const;
    void setDirecao(char novaDirecao);

    std::string getNomeDirecao() const;
    Maquina* getDestino(const Fabrica& fabrica) const;

    virtual char getSimbolo() const = 0;
    virtual std::string getNome() const = 0;
    virtual bool recebeItem(char item);
    virtual void preparaInstante();
    virtual void atua(Fabrica& fabrica);
    virtual std::string getResumoConteudo() const;
    std::string getDescricao() const;
};

#endif
