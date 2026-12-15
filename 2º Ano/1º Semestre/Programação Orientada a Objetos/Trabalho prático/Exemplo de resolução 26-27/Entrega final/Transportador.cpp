#include "Transportador.h"
#include "Item.h"
#include "Settings.h"

Transportador::Transportador(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna) {
}

Maquina* Transportador::duplica() const { return new Transportador(*this); }
std::string Transportador::getNome() const { return "Transportador"; }
int Transportador::getCusto() const { return Settings::transportador_custo; }

// Vazio mostra a seta da direcao; com um item mostra o caracter do item.
char Transportador::getSimbolo() const {
    if (item != nullptr) return item->getSimbolo();
    if (getDirecao() == 'c') return '^';
    if (getDirecao() == 'b') return 'v';
    if (getDirecao() == 'e') return '<';
    return '>';
}

// Aceita qualquer item, desde que esteja vazio.
bool Transportador::recebeItem(Item* novoItem) {
    if (item != nullptr) return false;
    item = novoItem;
    return true;
}

void Transportador::atua(Fabrica& fabrica) {
    // Um item que chegou neste instante so segue no proximo.
    if (item == nullptr || !itemNoInicio) return;
    if (entregaNaSaida(item, fabrica)) item = nullptr;
}
