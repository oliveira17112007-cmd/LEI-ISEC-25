#include "Lancador.h"
#include "Fabrica.h"
#include "Item.h"
#include "Settings.h"

#include <cstdlib>

// Comeca carregado: o primeiro lancamento pode ser feito logo.
Lancador::Lancador(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna),
      probabilidadePerda(Settings::lancador_prob_perda),
      instantesDesdeLancamento(Settings::lancador_recarga) {
}

Maquina* Lancador::duplica() const { return new Lancador(*this); }
std::string Lancador::getNome() const { return "Lancador"; }
char Lancador::getSimbolo() const { return 'L'; }
int Lancador::getCusto() const { return Settings::lancador_custo; }

// Aceita qualquer item, mas so se nao tiver nenhum por lancar.
bool Lancador::recebeItem(Item* novoItem) {
    if (item != nullptr) return false;
    item = novoItem;
    return true;
}

void Lancador::atua(Fabrica& fabrica) {
    instantesDesdeLancamento++;

    // So lanca itens que ja estavam no lancador no inicio do instante.
    if (item == nullptr || !itemNoInicio) return;

    // Ainda a recarregar.
    if (instantesDesdeLancamento < calculaDuracao(Settings::lancador_recarga, fabrica)) return;

    if (rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento(getIdentificacao() + " perdeu " + item->getSimbolo());
    } else {
        fabrica.registaVenda(*item);
        fabrica.registaEvento("enviado " + std::string(1, item->getSimbolo()) +
                              " (+" + std::to_string(item->getValor()) + " creditos)");
    }

    delete item;
    item = nullptr;
    instantesDesdeLancamento = 0;
}

int Lancador::getCustoMelhoria() const {
    if (probabilidadePerda <= 0) return 0;
    return Settings::lancador_melhoria_custo;
}

void Lancador::melhora() {
    probabilidadePerda -= Settings::lancador_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}

std::string Lancador::getDetalhes(const Fabrica& fabrica) const {
    int recarga = calculaDuracao(Settings::lancador_recarga, fabrica);
    std::string texto = "Probabilidade de perda: " + std::to_string(probabilidadePerda) + "%";
    if (instantesDesdeLancamento >= recarga) {
        texto += "\nRecarga: pronto a lancar";
    } else {
        texto += "\nRecarga: " + std::to_string(instantesDesdeLancamento) + " de " +
                 std::to_string(recarga) + " instantes";
    }
    return texto;
}
