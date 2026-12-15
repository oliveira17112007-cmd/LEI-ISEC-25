#include "Simulador.h"
#include "Comandos.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

Simulador::Simulador()
    : ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas),
      fabrica(), fabricaCriada(false), emExecucao(true), profundidadeExecuta(0) {
    // Tabela unica com um objeto de cada comando (usada para executar e para a ajuda).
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

void Simulador::processaLinha(const std::string& linha) {
    std::istringstream entrada(linha);
    std::string nomeComando;
    if (!(entrada >> nomeComando)) return;

    std::string parametros;
    std::getline(entrada, parametros);

    Comando* comando = procuraComando(nomeComando);
    if (comando == nullptr) {
        std::cout << "Comando desconhecido. Escreva ajuda para consultar a lista.\n";
        return;
    }

    if (comando->precisaFabrica() && !fabricaCriada) {
        std::cout << "Crie primeiro a fabrica com fabrica ou carrega.\n";
        return;
    }

    comando->executa(*this, parametros);
}

void Simulador::atualizaEcra() {
    if (!fabricaCriada) return;
    fabrica.desenha(ecra);
    ecra.mostra();
}

bool Simulador::criaFabrica(int linhas, int colunas) {
    if (fabricaCriada) return false;
    if (!fabrica.criaAleatoria(linhas, colunas)) return false;
    fabricaCriada = true;
    atualizaEcra();
    if (fabrica.getTerrenosNaoColocados() > 0) {
        std::cout << "Aviso: a fabrica e pequena e nao couberam " << fabrica.getTerrenosNaoColocados()
                  << " crateras/depositos.\n";
    }
    return true;
}

bool Simulador::carregaFabrica(const std::string& nomeFicheiro, std::string& erro) {
    if (fabricaCriada) { erro = "A fabrica ja foi criada."; return false; }
    if (!fabrica.carregaMapa(nomeFicheiro, erro)) return false;
    fabricaCriada = true;
    atualizaEcra();
    return true;
}

bool Simulador::compra(char tipo, const std::string& coordenada, char direcao, std::string& erro) {
    int linha = coordenada[0] - 'a';
    int coluna = coordenada[1] - 'a';
    if (!fabrica.compraMaquina(tipo, linha, coluna, direcao, erro)) return false;
    atualizaEcra();
    return true;
}

bool Simulador::vende(const std::string& coordenada, std::string& erro) {
    int linha = coordenada[0] - 'a';
    int coluna = coordenada[1] - 'a';
    if (!fabrica.vendeMaquina(linha, coluna, erro)) return false;
    atualizaEcra();
    return true;
}

bool Simulador::roda(const std::string& coordenada, char direcao, std::string& erro) {
    int linha = coordenada[0] - 'a';
    int coluna = coordenada[1] - 'a';
    if (!fabrica.rodaMaquina(linha, coluna, direcao, erro)) return false;
    atualizaEcra();
    return true;
}

bool Simulador::avanca(int numeroInstantes) {
    for (int i = 0; i < numeroInstantes; i++) {
        fabrica.avancaInstante();
        atualizaEcra();
    }
    return true;
}

bool Simulador::mostraPosicao(int linha, int coluna, int raio) const {
    if (linha < 0 || linha >= fabrica.getLinhas() ||
        coluna < 0 || coluna >= fabrica.getColunas()) {
        std::cout << "A posicao esta fora dos limites da fabrica ("
                  << fabrica.getLinhas() << " linhas x " << fabrica.getColunas() << " colunas).\n";
        return false;
    }
    fabrica.mostraPosicoes(linha, coluna, raio);
    return true;
}

bool Simulador::temFabrica() const { return fabricaCriada; }

bool Simulador::coordenadaDentroFabrica(const std::string& coordenada) const {
    if (!fabricaCriada || coordenada.size() != 2) return false;

    int linha = coordenada[0] - 'a';
    int coluna = coordenada[1] - 'a';

    return linha >= 0 && linha < fabrica.getLinhas() &&
           coluna >= 0 && coluna < fabrica.getColunas();
}
void Simulador::mostraEstado() const { fabrica.mostraEstado(); }

bool Simulador::mostraAjuda(const std::string& nomeComando) const {
    if (nomeComando.empty()) {
        std::cout << "Comandos disponiveis:\n";
        for (int i = 0; i < numComandos; i++) {
            std::cout << "  " << comandos[i]->getSintaxe() << "\n";
        }
        std::cout << "Escreva ajuda <comando> para ver a ajuda detalhada.\n";
        return true;
    }

    Comando* comando = procuraComando(nomeComando);
    if (comando == nullptr) {
        std::cout << "Nao existe o comando " << nomeComando << ". Escreva ajuda para ver a lista.\n";
        return false;
    }
    std::cout << comando->getAjuda() << "\n";
    return true;
}

bool Simulador::executaFicheiro(const std::string& nomeFicheiro) {
    // Evita recursao infinita (um ficheiro que executa o proprio ficheiro).
    if (profundidadeExecuta >= maxExecutaAninhado) {
        std::cout << "Demasiados ficheiros executados uns dentro dos outros (maximo "
                  << maxExecutaAninhado << ").\n";
        return false;
    }

    std::ifstream ficheiro(nomeFicheiro.c_str());
    if (!ficheiro) {
        std::cout << "Nao foi possivel abrir o ficheiro " << nomeFicheiro << ".\n";
        return false;
    }

    profundidadeExecuta++;
    std::string linha;
    while (emExecucao && std::getline(ficheiro, linha)) {
        std::cout << "> " << linha << "\n";
        processaLinha(linha);
    }
    profundidadeExecuta--;
    return true;
}

void Simulador::encerra() {
    emExecucao = false;
    std::cout << "Simulacao terminada.\n";
}
