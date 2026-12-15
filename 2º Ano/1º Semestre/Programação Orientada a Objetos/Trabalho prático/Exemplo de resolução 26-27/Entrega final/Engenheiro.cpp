#include "Engenheiro.h"

Engenheiro::Engenheiro(int numero, const std::string& nomeEngenheiro)
    : id(numero), nome(nomeEngenheiro), maquina(nullptr) {
}

int Engenheiro::getId() const { return id; }
std::string Engenheiro::getNome() const { return nome; }
Maquina* Engenheiro::getMaquina() const { return maquina; }
bool Engenheiro::estaLivre() const { return maquina == nullptr; }

void Engenheiro::atribui(Maquina* novaMaquina) { maquina = novaMaquina; }
void Engenheiro::liberta() { maquina = nullptr; }
