#include "Terreno.h"

#include <sstream>

Terreno::Terreno() : tipo(TipoTerreno::Solo), quantidade(0) {
}

Terreno::Terreno(TipoTerreno tipoTerreno, int quantidadeInicial)
    : tipo(tipoTerreno), quantidade(quantidadeInicial) {
    if (quantidade < 0) {
        quantidade = 0;
    }
}

TipoTerreno Terreno::getTipo() const {
    return tipo;
}

int Terreno::getQuantidade() const {
    return quantidade;
}

char Terreno::getSimbolo() const {
    switch (tipo) {
        case TipoTerreno::Solo:
            return ' ';
        case TipoTerreno::Cratera:
            return '#';
        case TipoTerreno::DepositoFerro:
            return '%';
        case TipoTerreno::DepositoSilicio:
            return '$';
        case TipoTerreno::DepositoGelo:
            return '~';
    }

    return ' ';
}

std::string Terreno::getDescricao() const {
    std::string descricao;

    switch (tipo) {
        case TipoTerreno::Solo:
            descricao = "Solo";
            break;
        case TipoTerreno::Cratera:
            descricao = "Cratera";
            break;
        case TipoTerreno::DepositoFerro:
            descricao = "Deposito de ferro";
            break;
        case TipoTerreno::DepositoSilicio:
            descricao = "Deposito de silicio";
            break;
        case TipoTerreno::DepositoGelo:
            descricao = "Deposito de gelo";
            break;
    }

    if (tipo == TipoTerreno::DepositoFerro ||
        tipo == TipoTerreno::DepositoSilicio ||
        tipo == TipoTerreno::DepositoGelo) {
        std::ostringstream texto;
        texto << descricao << "\nQuantidade disponivel: " << quantidade;
        return texto.str();
    }

    return descricao;
}
