#include "Maquina.h"
#include "Fabrica.h"

Maquina::Maquina(char direcao, int custo, int linha, int coluna)
    : direcao(direcao), custo(custo), linha(linha), coluna(coluna) {
}

Maquina::~Maquina() {
}

char Maquina::getDirecao() const { return direcao; }
int Maquina::getCusto() const { return custo; }
int Maquina::getLinha() const { return linha; }
int Maquina::getColuna() const { return coluna; }
void Maquina::setDirecao(char novaDirecao) { direcao = novaDirecao; }

std::string Maquina::getNomeDirecao() const {
    if (direcao == 'c') return "cima";
    if (direcao == 'b') return "baixo";
    if (direcao == 'e') return "esquerda";
    return "direita";
}

Maquina* Maquina::getDestino(const Fabrica& fabrica) const {
    int linhaDestino = linha;
    int colunaDestino = coluna;

    if (direcao == 'c') linhaDestino--;
    else if (direcao == 'b') linhaDestino++;
    else if (direcao == 'e') colunaDestino--;
    else colunaDestino++;

    return fabrica.getMaquina(linhaDestino, colunaDestino);
}

bool Maquina::recebeItem(char) { return false; }
void Maquina::preparaInstante() { }
void Maquina::atua(Fabrica&) { }

std::string Maquina::getResumoConteudo() const {
    return "nenhum";
}

std::string Maquina::getDetalhes() const {
    return "";
}

std::string Maquina::getDescricao() const {
    std::string texto = "Maquina: " + getNome();
    texto += "\nDirecao de saida: " + getNomeDirecao();
    texto += "\nCusto de compra: " + std::to_string(custo) + " creditos";
    texto += "\nConteudo: " + getResumoConteudo();
    texto += getDetalhes();
    return texto;
}
