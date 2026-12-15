#include "Ecra.h"

#include <iostream>

Ecra::Ecra(int numeroLinhas, int numeroColunas)
    : linhas(numeroLinhas),
      colunas(numeroColunas),
      cursorLinha(0),
      cursorColuna(0) {
    if (linhas < 1 || linhas > Settings::ecra_max_linhas ||
        colunas < 1 || colunas > Settings::ecra_max_colunas) {
        linhas = 0;
        colunas = 0;
    }

    limpa();
}

void Ecra::limpa() {
    for (int linha = 0; linha < Settings::ecra_max_linhas; ++linha) {
        for (int coluna = 0; coluna < Settings::ecra_max_colunas; ++coluna) {
            buffer[linha][coluna] = ' ';
        }
    }

    cursorLinha = 0;
    cursorColuna = 0;
}

void Ecra::posicionaCursor(int linha, int coluna) {
    cursorLinha = linha;
    cursorColuna = coluna;
}

void Ecra::escreve(char caractere) {
    if (cursorLinha >= 0 && cursorLinha < linhas &&
        cursorColuna >= 0 && cursorColuna < colunas) {
        buffer[cursorLinha][cursorColuna] = caractere;
    }

    ++cursorColuna;
}

void Ecra::escreve(const std::string& texto) {
    for (int i = 0; i < static_cast<int>(texto.size()); i++) {
        escreve(texto[i]);
    }
}

void Ecra::escreve(int linha, int coluna, char caractere) {
    posicionaCursor(linha, coluna);
    escreve(caractere);
}

void Ecra::escreve(int linha, int coluna, const std::string& texto) {
    posicionaCursor(linha, coluna);
    escreve(texto);
}

void Ecra::moldura(int linha, int coluna, int altura, int largura) {
    if (altura < 2 || largura < 2) {
        return;
    }

    escreve(linha, coluna, '+');
    escreve(linha, coluna + largura - 1, '+');
    escreve(linha + altura - 1, coluna, '+');
    escreve(linha + altura - 1, coluna + largura - 1, '+');

    for (int deslocamento = 1; deslocamento < largura - 1; ++deslocamento) {
        escreve(linha, coluna + deslocamento, '-');
        escreve(linha + altura - 1, coluna + deslocamento, '-');
    }

    for (int deslocamento = 1; deslocamento < altura - 1; ++deslocamento) {
        escreve(linha + deslocamento, coluna, '|');
        escreve(linha + deslocamento, coluna + largura - 1, '|');
    }
}

void Ecra::mostra() const {
    if (linhas == 0 || colunas == 0) {
        return;
    }

    // O conteudo e montado numa so cadeia e enviado para a consola de uma vez.
    std::string saida;
    for (int linha = 0; linha < linhas; ++linha) {
        for (int coluna = 0; coluna < colunas; ++coluna) {
            saida += buffer[linha][coluna];
        }
        saida += '\n';
    }
    std::cout << saida;
}
