#include "ComandoMelhora.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoMelhora::getNome() const { return "melhora"; }
std::string ComandoMelhora::getSintaxe() const { return "melhora <lc>"; }

void ComandoMelhora::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }

    int linha = 0;
    int coluna = 0;
    if (!lerPosicao(parametros[0], linha, coluna)) {
        std::cout << "Posicao invalida: use duas letras (linha e coluna), por exemplo hi.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().melhoraMaquina(linha, coluna, erro)) {
        std::cout << "Melhoria nao feita: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
    std::cout << "Maquina em " << parametros[0] << " melhorada.\n";
}

std::string ComandoMelhora::getAjuda() const {
    std::string efeito = "melhora a maquina conforme o seu tipo, pagando o custo indicado: perfuradora (-" +
        std::to_string(Settings::perfuradora_melhoria_reducao_prob) + "% de perda, custa " +
        std::to_string(Settings::perfuradora_melhoria_custo) + "), silo (-" +
        std::to_string(Settings::silo_melhoria_reducao_prob) + "% de perda, custa " +
        std::to_string(Settings::silo_melhoria_custo) + "), lancador (-" +
        std::to_string(Settings::lancador_melhoria_reducao_prob) + "% de perda, custa " +
        std::to_string(Settings::lancador_melhoria_custo) + "), oficina (-" +
        std::to_string(Settings::oficina_melhoria_reducao_duracao) + " instante de producao, custa " +
        std::to_string(Settings::oficina_melhoria_custo) + ", no maximo " +
        std::to_string(Settings::oficina_melhoria_max) +
        " vez). Transportador e refinaria nao sao melhoraveis.";

    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina a melhorar (duas letras).",
        efeito,
        "a posicao e invalida ou esta fora da fabrica, nao ha maquina, a maquina nao e melhoravel ou ja esta no maximo, ou nao ha creditos suficientes.",
        "melhora hi");
}
