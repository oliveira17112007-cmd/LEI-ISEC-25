#include "Perfuradora.h"
#include "Fabrica.h"
#include "Item.h"
#include "Settings.h"

#include <cstdlib>

Perfuradora::Perfuradora(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna),
      probabilidadePerda(Settings::perfuradora_prob_perda), progresso(0) {
}

Maquina* Perfuradora::duplica() const { return new Perfuradora(*this); }
std::string Perfuradora::getNome() const { return "Perfuradora"; }
char Perfuradora::getSimbolo() const { return 'P'; }
int Perfuradora::getCusto() const { return Settings::perfuradora_custo; }

void Perfuradora::atua(Fabrica& fabrica) {
    // Se tem um item por entregar, tenta entrega-lo e nao extrai mais nada.
    if (item != nullptr) {
        if (entregaNaSaida(item, fabrica)) item = nullptr;
        return;
    }

    // Sem item: conta o tempo ate a proxima extracao.
    progresso++;
    if (progresso < calculaDuracao(Settings::perfuradora_periodo, fabrica)) return;
    progresso = 0;

    // So um deposito devolve materia-prima; noutro terreno nao extrai nada.
    Item* extraido = fabrica.extraiMateria(getLinha(), getColuna());
    if (extraido == nullptr) return;

    if (rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento(getIdentificacao() + " perdeu " + extraido->getSimbolo());
        delete extraido;
    } else {
        // O item extraido so e entregue no instante seguinte.
        item = extraido;
        fabrica.registaEvento(getIdentificacao() + " extraiu " + item->getSimbolo());
    }
}

// Pode ser melhorada enquanto a probabilidade de perda for maior que 0.
int Perfuradora::getCustoMelhoria() const {
    if (probabilidadePerda <= 0) return 0;
    return Settings::perfuradora_melhoria_custo;
}

void Perfuradora::melhora() {
    probabilidadePerda -= Settings::perfuradora_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}

std::string Perfuradora::getDetalhes(const Fabrica& fabrica) const {
    std::string texto = "Probabilidade de perda: " + std::to_string(probabilidadePerda) + "%";
    texto += "\nProgresso da extracao: " + std::to_string(progresso) + " de " +
             std::to_string(calculaDuracao(Settings::perfuradora_periodo, fabrica)) + " instantes";
    return texto;
}
