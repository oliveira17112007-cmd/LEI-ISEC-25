#include "ComandoLPosicao.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoLPosicao::getNome() const { return "lposicao"; }
std::string ComandoLPosicao::getSintaxe() const { return "lposicao <lc> [n]"; }

void ComandoLPosicao::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.empty() || parametros.size() > 2) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[0], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo df.\n";
        return;
    }

    // Sem n, mostra apenas a propria posicao (raio 0).
    int raio = 0;
    if (parametros.size() == 2) {
        if (!lerInteiro(parametros[1], raio) || raio < 0) {
            std::cout << "O raio tem de ser um inteiro nao negativo.\n";
            return;
        }
    }

    Fabrica& fabrica = simulador.getFabrica();
    if (!fabrica.posicaoValida(linha, coluna)) {
        std::cout << "A posicao esta fora da fabrica.\n";
        return;
    }
    fabrica.mostraPosicoes(linha, coluna, raio);
}

std::string ComandoLPosicao::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao (duas letras); [n] raio, inteiro nao negativo (opcional).",
        "mostra o terreno (e a quantidade, se for deposito) e toda a informacao da maquina da posicao: itens, melhorias e progresso. Com n, mostra todas as posicoes do quadrado de raio n centrado em lc.",
        "a posicao e invalida ou esta fora da fabrica, n nao e um inteiro nao negativo, ou foram escritos parametros a mais.",
        "lposicao df 2");
}
