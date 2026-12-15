#include "Simulador.h"

#include "ComandoFim.h"
#include "ComandoFabrica.h"
#include "ComandoLPosicao.h"

#include <iostream>
#include <sstream>
#include <string>

Simulador::Simulador()
    : ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas),
      fabrica(),
      fabricaCriada(false),
      emExecucao(true) {
}

void Simulador::executar() {
    std::cout << "SIMULADOR DE FABRICA EM MARTE\n";
    std::cout << "Comandos disponiveis neste checkpoint: fabrica, lposicao, fim\n";
    std::cout << "Exemplo: fabrica 12 20\n\n";

    std::string linha;

    while (emExecucao) {
        std::cout << "> ";

        if (!std::getline(std::cin, linha)) {
            break;
        }

        processaLinha(linha);
    }

    if (emExecucao) {
        encerra();
    }
}

void Simulador::processaLinha(const std::string& linha) {
    std::istringstream entrada(linha);
    std::string nomeComando;

    if (!(entrada >> nomeComando)) {
        return;
    }

    std::string parametros;
    std::getline(entrada >> std::ws, parametros);

    ComandoFabrica comandoFabrica;
    ComandoLPosicao comandoLPosicao;
    ComandoFim comandoFim;
    Comando* comando = nullptr;

    if (nomeComando == "fabrica") {
        comando = &comandoFabrica;
    } else if (nomeComando == "lposicao") {
        comando = &comandoLPosicao;
    } else if (nomeComando == "fim") {
        comando = &comandoFim;
    } else {
        std::cout << "Comando desconhecido neste checkpoint: " << nomeComando << '\n';
        return;
    }

    comando->executa(*this, parametros);
}

bool Simulador::criaFabrica(int linhas, int colunas) {
    if (fabricaCriada) {
        std::cout << "A fabrica ja foi criada e nao pode ser recriada.\n";
        return false;
    }

    if (!fabrica.criaAleatoria(linhas, colunas)) {
        std::cout << "Nao foi possivel criar a fabrica.\n";
        std::cout << "Use dimensoes entre 1 e 26 e garanta pelo menos 25 posicoes.\n";
        return false;
    }

    fabricaCriada = true;
    fabrica.desenha(ecra);
    ecra.mostra();

    return true;
}

bool Simulador::mostraTerreno(int linha, int coluna, const std::string& coordenada) const {
    if (!fabricaCriada) {
        std::cout << "Crie primeiro a fabrica com o comando fabrica.\n";
        return false;
    }

    std::string descricao;

    if (!fabrica.consultaTerreno(linha, coluna, descricao)) {
        std::cout << "A coordenada " << coordenada
                  << " esta fora dos limites da fabrica.\n";
        return false;
    }

    std::cout << "Posicao: " << coordenada << '\n';
    std::cout << "Terreno: " << descricao << '\n';
    return true;
}

bool Simulador::temFabrica() const {
    return fabricaCriada;
}

void Simulador::encerra() {
    emExecucao = false;
    std::cout << "Simulacao terminada.\n";
}
