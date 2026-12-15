#include "Fabrica.h"

#include <algorithm>
#include <array>
#include <random>

Fabrica::Fabrica()
    : linhas(0),
      colunas(0),
      creditos(Settings::fabrica_creditos_iniciais),
      instante(0) {
}

bool Fabrica::criaAleatoria(int numeroLinhas, int numeroColunas) {
    if (numeroLinhas < 1 || numeroLinhas > Settings::fabrica_max_linhas ||
        numeroColunas < 1 || numeroColunas > Settings::fabrica_max_colunas) {
        return false;
    }

    const int totalPosicoes = numeroLinhas * numeroColunas;
    const int totalEspeciais = Settings::fabrica_num_crateras +
                               Settings::fabrica_num_depositos_ferro +
                               Settings::fabrica_num_depositos_silicio +
                               Settings::fabrica_num_depositos_gelo;

    if (totalPosicoes < totalEspeciais) {
        return false;
    }

    linhas = numeroLinhas;
    colunas = numeroColunas;
    creditos = Settings::fabrica_creditos_iniciais;
    instante = 0;

    for (int linha = 0; linha < linhas; ++linha) {
        for (int coluna = 0; coluna < colunas; ++coluna) {
            posicoes[linha][coluna] = Posicao();
        }
    }

    std::array<int, Settings::fabrica_max_linhas * Settings::fabrica_max_colunas> indices{};

    for (int indice = 0; indice < totalPosicoes; ++indice) {
        indices[indice] = indice;
    }

    std::random_device aleatorio;
    std::mt19937 gerador(aleatorio());
    std::shuffle(indices.begin(), indices.begin() + totalPosicoes, gerador);

    int proximoIndice = 0;

    for (int i = 0; i < Settings::fabrica_num_crateras; ++i) {
        const int indice = indices[proximoIndice++];
        const int linha = indice / colunas;
        const int coluna = indice % colunas;

        posicoes[linha][coluna].setTerreno(Terreno(TipoTerreno::Cratera, 0));
    }

    std::uniform_int_distribution<int> quantidadeDeposito(
        Settings::deposito_quantidade_min,
        Settings::deposito_quantidade_max
    );

    for (int i = 0; i < Settings::fabrica_num_depositos_ferro; ++i) {
        const int indice = indices[proximoIndice++];
        const int linha = indice / colunas;
        const int coluna = indice % colunas;

        posicoes[linha][coluna].setTerreno(
            Terreno(TipoTerreno::DepositoFerro, quantidadeDeposito(gerador))
        );
    }

    for (int i = 0; i < Settings::fabrica_num_depositos_silicio; ++i) {
        const int indice = indices[proximoIndice++];
        const int linha = indice / colunas;
        const int coluna = indice % colunas;

        posicoes[linha][coluna].setTerreno(
            Terreno(TipoTerreno::DepositoSilicio, quantidadeDeposito(gerador))
        );
    }

    for (int i = 0; i < Settings::fabrica_num_depositos_gelo; ++i) {
        const int indice = indices[proximoIndice++];
        const int linha = indice / colunas;
        const int coluna = indice % colunas;

        posicoes[linha][coluna].setTerreno(
            Terreno(TipoTerreno::DepositoGelo, quantidadeDeposito(gerador))
        );
    }

    return true;
}

void Fabrica::desenha(Ecra& ecra) const {
    if (linhas == 0 || colunas == 0) {
        return;
    }

    ecra.limpa();
    ecra.escreve(0, 0, "SIMULADOR DE FABRICA EM MARTE");

    const int margemEsquerda = 0;
    const int topo = 2;
    const int larguraFabrica = colunas + 6;
    const int alturaFabrica = linhas + 3;

    ecra.moldura(topo, margemEsquerda, alturaFabrica, larguraFabrica);
    ecra.escreve(topo + 1, margemEsquerda + 2, " ");

    for (int coluna = 0; coluna < colunas; ++coluna) {
        const char letra = static_cast<char>('A' + coluna);
        ecra.escreve(topo + 1, margemEsquerda + 4 + coluna, letra);
    }

    for (int linha = 0; linha < linhas; ++linha) {
        const char letraLinha = static_cast<char>('A' + linha);
        ecra.escreve(topo + 2 + linha, margemEsquerda + 2, letraLinha);

        for (int coluna = 0; coluna < colunas; ++coluna) {
            ecra.escreve(topo + 2 + linha, margemEsquerda + 4 + coluna,
                         posicoes[linha][coluna].getSimbolo());
        }
    }

    const int painelColuna = colunas + 8;
    ecra.moldura(topo, painelColuna, 12, 30);
    ecra.escreve(topo + 1, painelColuna + 2, "ESTADO DA FABRICA");
    ecra.escreve(topo + 3, painelColuna + 2, "Instante: " + std::to_string(instante));
    ecra.escreve(topo + 4, painelColuna + 2, "Creditos: " + std::to_string(creditos));
    ecra.escreve(topo + 5, painelColuna + 2, "Maquinas: 0");
    ecra.escreve(topo + 6, painelColuna + 2, "Engenheiros: 0");
    ecra.escreve(topo + 8, painelColuna + 2, "No ultimo instante:");
    ecra.escreve(topo + 9, painelColuna + 2, "Fabrica criada.");
}

bool Fabrica::consultaTerreno(int linha, int coluna, std::string& descricao) const {
    if (linha < 0 || linha >= linhas || coluna < 0 || coluna >= colunas) {
        return false;
    }

    descricao = posicoes[linha][coluna].getTerreno().getDescricao();
    return true;
}

int Fabrica::getLinhas() const {
    return linhas;
}

int Fabrica::getColunas() const {
    return colunas;
}

int Fabrica::getCreditos() const {
    return creditos;
}

int Fabrica::getInstante() const {
    return instante;
}
