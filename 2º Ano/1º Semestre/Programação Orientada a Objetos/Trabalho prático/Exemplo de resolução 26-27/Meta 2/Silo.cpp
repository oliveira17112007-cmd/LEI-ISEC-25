#include "Silo.h"
#include "Fabrica.h"
#include "Settings.h"

#include <cstdlib>

Silo::NoItem::NoItem(char valor) : item(valor), seguinte(nullptr) {
}

Silo::Silo(char direcao, int linha, int coluna)
    : Maquina(direcao, Settings::silo_custo, linha, coluna),
      primeiro(nullptr), ultimo(nullptr), quantidade(0), quantidadeNoInicio(0),
      probabilidadePerda(Settings::silo_prob_perda) {
}

Silo::~Silo() {
    while (primeiro != nullptr) {
        removePrimeiro();
    }
}

void Silo::removePrimeiro() {
    if (primeiro == nullptr) return;
    NoItem* apagar = primeiro;
    primeiro = primeiro->seguinte;
    delete apagar;
    quantidade--;
    if (primeiro == nullptr) ultimo = nullptr;
}

char Silo::getSimbolo() const { return 'S'; }

std::string Silo::getNome() const { return "Silo"; }

bool Silo::recebeItem(char item) {
    if (item != 'f' && item != 's' && item != 'g' &&
        item != 'p' && item != 'i' && item != 'a' && item != 'k') {
        return false;
    }

    NoItem* novo = new NoItem(item);
    if (primeiro == nullptr) {
        primeiro = novo;
        ultimo = novo;
    } else {
        ultimo->seguinte = novo;
        ultimo = novo;
    }
    quantidade++;
    return true;
}

void Silo::preparaInstante() {
    quantidadeNoInicio = quantidade;
}

void Silo::atua(Fabrica& fabrica) {
    if (primeiro == nullptr || quantidadeNoInicio == 0) return;

    int itensAntigos = quantidadeNoInicio;

    // Em cada instante, o item mais antigo pode perder-se.
    if (rand() % 100 < probabilidadePerda) {
        removePrimeiro();
        itensAntigos--;
    }

    // Se ainda existir um item que ja estava no silo no inicio do instante,
    // tenta entregar esse item. Um item acabado de receber fica no silo.
    if (itensAntigos > 0 && primeiro != nullptr) {
        Maquina* destino = getDestino(fabrica);
        if (destino != nullptr && destino->recebeItem(primeiro->item)) {
            removePrimeiro();
        }
    }
    quantidadeNoInicio = 0;
}

std::string Silo::getDetalhes() const {
    std::string texto = "\nProbabilidade de perda: " + std::to_string(probabilidadePerda) + "%";
    texto += "\nQuantidade: " + std::to_string(quantidade);
    texto += "\n(itens listados do mais antigo para o mais recente)";
    return texto;
}

std::string Silo::getResumoConteudo() const {
    if (primeiro == nullptr) return "nenhum";

    std::string texto;
    NoItem* atual = primeiro;
    while (atual != nullptr) {
        if (!texto.empty()) texto += " -> ";
        texto += atual->item;
        atual = atual->seguinte;
    }
    return texto;
}

int Silo::getQuantidade() const { return quantidade; }
