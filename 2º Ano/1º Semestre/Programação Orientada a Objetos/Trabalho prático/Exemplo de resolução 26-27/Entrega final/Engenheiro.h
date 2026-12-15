#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>

class Maquina;

// Engenheiro contratado pela fabrica. Pode estar livre ou associado a uma maquina.
// O ponteiro para a maquina nao e de posse: quem e dona das maquinas e a Fabrica.
class Engenheiro {
private:
    int id;
    std::string nome;
    Maquina* maquina;

public:
    Engenheiro(int numero, const std::string& nomeEngenheiro);

    int getId() const;
    std::string getNome() const;
    Maquina* getMaquina() const;
    bool estaLivre() const;

    void atribui(Maquina* novaMaquina);
    void liberta();
};

#endif
