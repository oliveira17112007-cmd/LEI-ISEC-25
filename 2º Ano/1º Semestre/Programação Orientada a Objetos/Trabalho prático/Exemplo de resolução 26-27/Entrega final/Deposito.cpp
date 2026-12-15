#include "Deposito.h"
#include "Settings.h"

#include <cstdlib>

// A quantidade inicial e aleatoria, entre os limites definidos em Settings.
Deposito::Deposito() {
    quantidade = Settings::deposito_quantidade_min +
                 rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
}

std::string Deposito::getDescricao() const {
    return "Deposito de " + getNomeMateria() + " (quantidade: " + std::to_string(quantidade) + ")";
}

// Retira uma unidade de materia-prima, se ainda houver.
Item* Deposito::extrai() {
    if (quantidade <= 0) return nullptr;
    quantidade--;
    return criaItem();
}

bool Deposito::estaEsgotado() const { return quantidade <= 0; }
