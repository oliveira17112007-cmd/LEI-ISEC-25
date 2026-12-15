#include "ComandoVende.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoVende::getNome() const { return "vende"; }
std::string ComandoVende::getSintaxe() const { return "vende <lc>"; }

void ComandoVende::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[0], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo ce.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().vendeMaquina(linha, coluna, erro)) {
        std::cout << "Venda impossivel: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
}

std::string ComandoVende::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina a vender (duas letras).",
        "vende a maquina: a fabrica recebe " + std::to_string(Settings::maquina_percentagem_venda) +
            "% do custo de compra, os itens que estavam dentro da maquina perdem-se e os engenheiros associados ficam livres.",
        "a posicao e invalida, esta fora da fabrica ou nao tem nenhuma maquina.",
        "vende ce");
}
