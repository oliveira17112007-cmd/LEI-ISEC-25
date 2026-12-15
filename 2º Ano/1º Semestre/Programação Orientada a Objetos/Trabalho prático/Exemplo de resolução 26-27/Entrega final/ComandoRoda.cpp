#include "ComandoRoda.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoRoda::getNome() const { return "roda"; }
std::string ComandoRoda::getSintaxe() const { return "roda <lc> <dir>"; }

void ComandoRoda::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 2) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[0], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo ce.\n";
        return;
    }
    char direcao = ' ';
    if (!lerDirecao(parametros[1], direcao)) {
        std::cout << "Direcao invalida: use c, b, e ou d.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().rodaMaquina(linha, coluna, direcao, erro)) {
        std::cout << "Nao foi possivel rodar: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
}

std::string ComandoRoda::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina (duas letras); <dir> nova direcao de saida: c cima, b baixo, e esquerda, d direita.",
        "muda a direcao de saida da maquina que esta na posicao indicada.",
        "a posicao ou a direcao sao invalidas, a posicao esta fora da fabrica ou nao tem nenhuma maquina.",
        "roda ce b");
}
