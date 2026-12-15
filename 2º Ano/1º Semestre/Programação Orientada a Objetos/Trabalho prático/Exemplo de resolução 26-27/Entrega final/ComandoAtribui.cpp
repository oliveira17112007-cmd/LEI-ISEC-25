#include "ComandoAtribui.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoAtribui::getNome() const { return "atribui"; }
std::string ComandoAtribui::getSintaxe() const { return "atribui <id> <lc>"; }

void ComandoAtribui::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 2) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int id = 0;
    if (!lerInteiro(parametros[0], id) || id <= 0) {
        std::cout << "O numero do engenheiro tem de ser um inteiro positivo.\n";
        return;
    }
    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[1], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo hr.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().atribuiEngenheiro(id, linha, coluna, erro)) {
        std::cout << "Atribuicao impossivel: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
    std::cout << "Engenheiro " << id << " atribuido a maquina em " << parametros[1] << ".\n";
}

std::string ComandoAtribui::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<id> numero do engenheiro (inteiro positivo); <lc> posicao da maquina (duas letras).",
        "atribui o engenheiro a maquina da posicao indicada; se estava noutra maquina, deixa de estar. Cada engenheiro reduz 1 instante a duracao da operacao (perfuradora, refinaria, oficina, lancador).",
        "o id nao e um inteiro positivo ou nao existe, a posicao e invalida, esta fora da fabrica ou nao tem maquina.",
        "atribui 2 hr");
}
