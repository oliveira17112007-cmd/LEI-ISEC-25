#include "Item.h"

Item::Item(const std::string& nomeItem, char simboloItem, int valorItem)
    : nome(nomeItem), simbolo(simboloItem), valor(valorItem) {
}

Item::~Item() {
}

std::string Item::getNome() const { return nome; }
char Item::getSimbolo() const { return simbolo; }
int Item::getValor() const { return valor; }

bool Item::eMateriaPrima() const { return false; }

Item* Item::refina() const { return nullptr; }
