#include "Simulador.h"

#include "ComandoFabrica.h"
#include "ComandoCarrega.h"
#include "ComandoAvanca.h"
#include "ComandoCompra.h"
#include "ComandoVende.h"
#include "ComandoRoda.h"
#include "ComandoMelhora.h"
#include "ComandoContrata.h"
#include "ComandoAtribui.h"
#include "ComandoDespede.h"
#include "ComandoEstado.h"
#include "ComandoLPosicao.h"
#include "ComandoGrava.h"
#include "ComandoRecupera.h"
#include "ComandoExecuta.h"
#include "ComandoAjuda.h"
#include "ComandoFim.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

Simulador::Simulador()
    : ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas),
      emExecucao(true), profundidadeExecuta(0) {
    // Um objeto de cada comando (usados para executar e para a ajuda).
    comandos[0] = new ComandoFabrica();
    comandos[1] = new ComandoCarrega();
    comandos[2] = new ComandoAvanca();
    comandos[3] = new ComandoCompra();
    comandos[4] = new ComandoVende();
    comandos[5] = new ComandoRoda();
    comandos[6] = new ComandoMelhora();
    comandos[7] = new ComandoContrata();
    comandos[8] = new ComandoAtribui();
    comandos[9] = new ComandoDespede();
    comandos[10] = new ComandoEstado();
    comandos[11] = new ComandoLPosicao();
    comandos[12] = new ComandoGrava();
    comandos[13] = new ComandoRecupera();
    comandos[14] = new ComandoExecuta();
    comandos[15] = new ComandoAjuda();
    comandos[16] = new ComandoFim();
}

Simulador::~Simulador() {
    for (int i = 0; i < numComandos; i++) {
        delete comandos[i];
    }
}

Comando* Simulador::procuraComando(const std::string& nome) const {
    for (int i = 0; i < numComandos; i++) {
        if (comandos[i]->getNome() == nome) return comandos[i];
    }
    return nullptr;
}

void Simulador::executar() {
    std::cout << "SIMULADOR DE FABRICA EM MARTE\n";
    std::cout << "Escreva ajuda para consultar os comandos.\n\n";

    std::string linha;
    while (emExecucao) {
        std::cout << "> ";
        if (!std::getline(std::cin, linha)) {
            encerra();
        } else {
            processaLinha(linha);
        }
    }
}

// Processa uma linha de texto, venha ela do teclado ou de um ficheiro.
void Simulador::processaLinha(const std::string& linha) {
    // Separa a linha em palavras.
    std::istringstream entrada(linha);
    std::vector<std::string> palavras;
    std::string palavra;
    while (entrada >> palavra) {
        palavras.push_back(palavra);
    }
    if (palavras.empty()) return;

    // A primeira palavra e o comando; as restantes sao os parametros.
    Comando* comando = procuraComando(palavras[0]);
    if (comando == nullptr) {
        std::cout << "Comando desconhecido. Escreva ajuda para consultar a lista.\n";
        return;
    }
    if (comando->precisaFabrica() && !temFabrica()) {
        std::cout << "Crie primeiro a fabrica com fabrica ou carrega.\n";
        return;
    }

    std::vector<std::string> parametros(palavras.begin() + 1, palavras.end());
    comando->executa(*this, parametros);  // polimorfismo
}

Fabrica& Simulador::getFabrica() { return fabrica; }

bool Simulador::temFabrica() const { return fabrica.getLinhas() > 0; }

void Simulador::atualizaEcra() {
    if (!temFabrica()) return;
    fabrica.desenha(ecra);
    ecra.mostra();
}

void Simulador::mostraAjuda(const std::string& nomeComando) const {
    if (nomeComando.empty()) {
        std::cout << "Comandos disponiveis:\n";
        for (int i = 0; i < numComandos; i++) {
            std::cout << "  " << comandos[i]->getSintaxe() << "\n";
        }
        std::cout << "Escreva ajuda <comando> para ver a ajuda detalhada.\n";
        return;
    }

    Comando* comando = procuraComando(nomeComando);
    if (comando == nullptr) {
        std::cout << "Nao existe o comando " << nomeComando << ". Escreva ajuda para ver a lista.\n";
        return;
    }
    std::cout << comando->getAjuda() << "\n";
}

// Le um comando por linha do ficheiro e processa-o como se viesse do teclado.
void Simulador::executaFicheiro(const std::string& nomeFicheiro) {
    // Evita recursao infinita (um ficheiro que se executa a si proprio).
    if (profundidadeExecuta >= maxExecutaAninhado) {
        std::cout << "Demasiados ficheiros executados uns dentro dos outros (maximo "
                  << maxExecutaAninhado << ").\n";
        return;
    }

    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro) {
        std::cout << "Nao foi possivel abrir o ficheiro " << nomeFicheiro << ".\n";
        return;
    }

    profundidadeExecuta++;
    std::string linha;
    while (emExecucao && std::getline(ficheiro, linha)) {
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        std::cout << "> " << linha << "\n";
        processaLinha(linha);
    }
    profundidadeExecuta--;
}

// Guarda uma copia da fabrica (operator= faz copia profunda).
// Devolve true se ja existia uma copia com este nome (foi substituida).
bool Simulador::grava(const std::string& nome) {
    bool jaExistia = copias.count(nome) > 0;
    copias[nome] = fabrica;
    return jaExistia;
}

// Repoe a fabrica a partir da copia. A copia nao e eliminada.
bool Simulador::recupera(const std::string& nome) {
    if (copias.count(nome) == 0) return false;
    fabrica = copias[nome];
    return true;
}

void Simulador::encerra() {
    emExecucao = false;
    std::cout << "Simulacao terminada.\n";
}
