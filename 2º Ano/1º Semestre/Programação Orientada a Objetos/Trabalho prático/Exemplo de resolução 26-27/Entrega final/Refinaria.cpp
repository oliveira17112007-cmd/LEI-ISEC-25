#include "Refinaria.h"
#include "Fabrica.h"
#include "Item.h"
#include "Settings.h"

Refinaria::Refinaria(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna), aRefinar(false), progresso(0) {
}

Maquina* Refinaria::duplica() const { return new Refinaria(*this); }
std::string Refinaria::getNome() const { return "Refinaria"; }
char Refinaria::getSimbolo() const { return 'R'; }
int Refinaria::getCusto() const { return Settings::refinaria_custo; }

// Aceita apenas materias-primas, 1 de cada vez, e so se estiver vazia.
bool Refinaria::recebeItem(Item* novoItem) {
    if (item != nullptr || !novoItem->eMateriaPrima()) return false;
    item = novoItem;
    aRefinar = true;
    progresso = 0;
    return true;
}

void Refinaria::atua(Fabrica& fabrica) {
    // A contagem so comeca no instante seguinte ao da rececao.
    if (item == nullptr || !itemNoInicio) return;

    if (aRefinar) {
        progresso++;
        if (progresso >= calculaDuracao(Settings::refinaria_duracao, fabrica)) {
            // E a propria materia-prima que sabe em que se transforma.
            Item* produto = item->refina();
            delete item;
            item = produto;
            aRefinar = false;
            progresso = 0;
            fabrica.registaEvento(getIdentificacao() + " produziu " + item->getSimbolo());
        }
        return;
    }

    // Ja tem o produto refinado: tenta entrega-lo.
    if (entregaNaSaida(item, fabrica)) item = nullptr;
}

std::string Refinaria::getDetalhes(const Fabrica& fabrica) const {
    if (item == nullptr) return "Sem operacao em curso";
    if (!aRefinar) return "Produto refinado pronto a entregar";
    return "A refinar: " + std::to_string(progresso) + " de " +
           std::to_string(calculaDuracao(Settings::refinaria_duracao, fabrica)) + " instantes";
}
