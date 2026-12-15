#include "Maquina.h"
#include "Fabrica.h"
#include "Item.h"
#include "Settings.h"

Maquina::Maquina(char novaDirecao, int novaLinha, int novaColuna)
    : direcao(novaDirecao), linha(novaLinha), coluna(novaColuna), item(nullptr), itemNoInicio(false) {
}

// Copia profunda: a nova maquina fica com uma copia do item, e nao com o mesmo ponteiro.
Maquina::Maquina(const Maquina& outra)
    : direcao(outra.direcao), linha(outra.linha), coluna(outra.coluna),
      item(nullptr), itemNoInicio(outra.itemNoInicio) {
    if (outra.item != nullptr) item = outra.item->duplica();
}

Maquina& Maquina::operator=(const Maquina& outra) {
    if (this == &outra) return *this;

    delete item;
    item = nullptr;
    if (outra.item != nullptr) item = outra.item->duplica();

    direcao = outra.direcao;
    linha = outra.linha;
    coluna = outra.coluna;
    itemNoInicio = outra.itemNoInicio;
    return *this;
}

// A maquina e dona do seu item: se for vendida ou destruida, o item perde-se.
Maquina::~Maquina() {
    delete item;
}

char Maquina::getDirecao() const { return direcao; }
int Maquina::getLinha() const { return linha; }
int Maquina::getColuna() const { return coluna; }
void Maquina::setDirecao(char novaDirecao) { direcao = novaDirecao; }

std::string Maquina::getNomeDirecao() const {
    if (direcao == 'c') return "cima";
    if (direcao == 'b') return "baixo";
    if (direcao == 'e') return "esquerda";
    return "direita";
}

// Posicao escrita com duas letras, por exemplo "ce".
std::string Maquina::getPosicaoTexto() const {
    std::string texto;
    texto += static_cast<char>('a' + linha);
    texto += static_cast<char>('a' + coluna);
    return texto;
}

std::string Maquina::getIdentificacao() const {
    return getNome() + " " + getPosicaoTexto();
}

// Maquina que esta na posicao vizinha, na direcao de saida (ou nullptr).
Maquina* Maquina::getDestino(const Fabrica& fabrica) const {
    int linhaDestino = linha;
    int colunaDestino = coluna;

    if (direcao == 'c') linhaDestino--;
    else if (direcao == 'b') linhaDestino++;
    else if (direcao == 'e') colunaDestino--;
    else colunaDestino++;

    return fabrica.getMaquina(linhaDestino, colunaDestino);
}

// Tenta entregar um item a maquina vizinha. Se ela aceitar, passa a ser a dona
// do item. Se nao aceitar, o item fica nesta maquina, que fica parada.
bool Maquina::entregaNaSaida(Item* aEntregar, Fabrica& fabrica) {
    Maquina* destino = getDestino(fabrica);
    if (destino != nullptr && destino->recebeItem(aEntregar)) {
        return true;
    }
    fabrica.registaEvento(getIdentificacao() + " parada (cheia)");
    return false;
}

// Duracao de uma operacao: cada engenheiro associado reduz 1 instante,
// mas nunca fica abaixo do minimo definido em Settings.
int Maquina::calculaDuracao(int duracaoBase, const Fabrica& fabrica) const {
    int duracao = duracaoBase - fabrica.contaEngenheiros(this) * Settings::engenheiro_reducao_duracao;
    if (duracao < Settings::maquina_duracao_minima) duracao = Settings::maquina_duracao_minima;
    return duracao;
}

// Por omissao uma maquina nao aceita itens.
bool Maquina::recebeItem(Item*) {
    return false;
}

void Maquina::preparaInstante() {
    itemNoInicio = (item != nullptr);
}

// 0 significa que a maquina nao pode ser melhorada.
int Maquina::getCustoMelhoria() const {
    return 0;
}

void Maquina::melhora() {
}

std::string Maquina::getConteudo() const {
    if (item == nullptr) return "vazia";
    return item->getNome() + " (" + item->getSimbolo() + ")";
}

std::string Maquina::getDetalhes(const Fabrica&) const {
    return "";
}
