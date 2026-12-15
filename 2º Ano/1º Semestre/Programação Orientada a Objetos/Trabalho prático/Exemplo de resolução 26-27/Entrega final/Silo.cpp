#include "Silo.h"
#include "Fabrica.h"
#include "Item.h"
#include "Settings.h"

#include <cstdlib>

Silo::Silo(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna),
      itens(nullptr), quantidade(0), quantidadeNoInicio(0),
      probabilidadePerda(Settings::silo_prob_perda) {
}

// Construtor por copia: copia profunda (cada item e duplicado).
Silo::Silo(const Silo& outro)
    : Maquina(outro),
      itens(nullptr), quantidade(0), quantidadeNoInicio(outro.quantidadeNoInicio),
      probabilidadePerda(outro.probabilidadePerda) {
    copiaItens(outro);
}

Silo& Silo::operator=(const Silo& outro) {
    if (this == &outro) return *this;

    Maquina::operator=(outro);
    libertaItens();
    copiaItens(outro);
    quantidadeNoInicio = outro.quantidadeNoInicio;
    probabilidadePerda = outro.probabilidadePerda;
    return *this;
}

Silo::~Silo() {
    libertaItens();
}

// Cria um array com o mesmo tamanho do outro silo e duplica cada item.
void Silo::copiaItens(const Silo& outro) {
    quantidade = outro.quantidade;
    if (quantidade == 0) {
        itens = nullptr;
        return;
    }
    itens = new Item*[quantidade];
    for (int i = 0; i < quantidade; i++) {
        itens[i] = outro.itens[i]->duplica();
    }
}

// Liberta os itens e o proprio array.
void Silo::libertaItens() {
    for (int i = 0; i < quantidade; i++) {
        delete itens[i];
    }
    delete[] itens;
    itens = nullptr;
    quantidade = 0;
}

// Cria um array com mais uma posicao, copia os ponteiros e poe o novo no fim.
void Silo::adicionaNoFim(Item* novoItem) {
    Item** novo = new Item*[quantidade + 1];
    for (int i = 0; i < quantidade; i++) {
        novo[i] = itens[i];
    }
    novo[quantidade] = novoItem;

    delete[] itens;
    itens = novo;
    quantidade++;
}

// Tira o item mais antigo (posicao 0) e encolhe o array uma posicao.
// Devolve o item retirado: quem chama decide o que fazer com ele.
Item* Silo::retiraPrimeiro() {
    if (quantidade == 0) return nullptr;

    Item* primeiro = itens[0];

    Item** novo = nullptr;
    if (quantidade > 1) {
        novo = new Item*[quantidade - 1];
        for (int i = 1; i < quantidade; i++) {
            novo[i - 1] = itens[i];
        }
    }

    delete[] itens;
    itens = novo;
    quantidade--;
    return primeiro;
}

Maquina* Silo::duplica() const { return new Silo(*this); }
std::string Silo::getNome() const { return "Silo"; }
char Silo::getSimbolo() const { return 'S'; }
int Silo::getCusto() const { return Settings::silo_custo; }

// Aceita qualquer item, sem limite.
bool Silo::recebeItem(Item* novoItem) {
    adicionaNoFim(novoItem);
    return true;
}

void Silo::preparaInstante() {
    quantidadeNoInicio = quantidade;
}

void Silo::atua(Fabrica& fabrica) {
    // So os itens que ja estavam no silo no inicio do instante podem sair.
    int itensAntigos = quantidadeNoInicio;
    if (itensAntigos == 0) return;

    // Em cada instante, o item guardado ha mais tempo pode perder-se.
    if (rand() % 100 < probabilidadePerda) {
        Item* perdido = retiraPrimeiro();
        fabrica.registaEvento(getIdentificacao() + " perdeu " + perdido->getSimbolo());
        delete perdido;
        itensAntigos--;
    }

    // Tenta entregar o item guardado ha mais tempo.
    if (itensAntigos > 0) {
        if (entregaNaSaida(itens[0], fabrica)) {
            retiraPrimeiro();  // o item passou a pertencer a outra maquina
        }
    }
}

int Silo::getCustoMelhoria() const {
    if (probabilidadePerda <= 0) return 0;
    return Settings::silo_melhoria_custo;
}

void Silo::melhora() {
    probabilidadePerda -= Settings::silo_melhoria_reducao_prob;
    if (probabilidadePerda < 0) probabilidadePerda = 0;
}

std::string Silo::getConteudo() const {
    if (quantidade == 0) return "vazio";

    std::string texto = std::to_string(quantidade) + " itens:";
    for (int i = 0; i < quantidade; i++) {
        texto += " ";
        texto += itens[i]->getSimbolo();
    }
    return texto;
}

std::string Silo::getDetalhes(const Fabrica&) const {
    std::string texto = "Probabilidade de perda: " + std::to_string(probabilidadePerda) + "%";
    texto += "\n(itens listados do mais antigo para o mais recente)";
    return texto;
}
