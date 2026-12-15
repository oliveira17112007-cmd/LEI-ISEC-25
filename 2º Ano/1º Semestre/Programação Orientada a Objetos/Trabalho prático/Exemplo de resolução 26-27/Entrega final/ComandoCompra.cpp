#include "ComandoCompra.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoCompra::getNome() const { return "compra"; }
std::string ComandoCompra::getSintaxe() const { return "compra <tipo> <lc> <dir>"; }

void ComandoCompra::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 3) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    std::string tipo = parametros[0];
    if (tipo != "p" && tipo != "t" && tipo != "r" && tipo != "o" && tipo != "s" && tipo != "l") {
        std::cout << "Tipo invalido: use p, t, r, o, s ou l.\n";
        return;
    }
    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[1], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo ce.\n";
        return;
    }
    char direcao = ' ';
    if (!lerDirecao(parametros[2], direcao)) {
        std::cout << "Direcao invalida: use c, b, e ou d.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().compraMaquina(tipo[0], linha, coluna, direcao, erro)) {
        std::cout << "Compra impossivel: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
}

std::string ComandoCompra::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<tipo> p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador; <lc> posicao (duas letras); <dir> direcao de saida: c cima, b baixo, e esquerda, d direita.",
        "compra a maquina, coloca-a na posicao indicada com a direcao de saida dada e desconta o custo aos creditos.",
        "o tipo ou a direcao sao invalidos, a posicao esta fora da fabrica, ocupada ou e uma cratera, ou nao ha creditos suficientes.",
        "compra t ce d");
}
