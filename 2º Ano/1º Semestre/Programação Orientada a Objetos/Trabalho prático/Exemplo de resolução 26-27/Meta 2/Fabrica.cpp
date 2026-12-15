#include "Fabrica.h"
#include "Silo.h"
#include "Perfuradora.h"
#include "Transportador.h"
#include "Refinaria.h"
#include "Oficina.h"
#include "Lancador.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

Fabrica::Fabrica()
    : linhas(0), colunas(0), creditos(Settings::fabrica_creditos_iniciais),
      instante(0), resumoUltimoInstante("Ainda nao houve instantes."),
      engenheiros(0), enviadosFerro(0), enviadosSilicioBruto(0), enviadosGelo(0),
      enviadasPlacasFerro(0), enviadoSilicioPuro(0), enviadaAgua(0), enviadosKits(0),
      terrenosNaoColocados(0) {
}

Fabrica::~Fabrica() {
    for (int linha = 0; linha < Settings::fabrica_max_linhas; linha++) {
        for (int coluna = 0; coluna < Settings::fabrica_max_colunas; coluna++) {
            delete posicoes[linha][coluna].getMaquina();
            posicoes[linha][coluna].setMaquina(nullptr);
        }
    }
}

bool Fabrica::coordenadaValida(int linha, int coluna) const {
    return linha >= 0 && linha < linhas && coluna >= 0 && coluna < colunas;
}

bool Fabrica::colocaTerrenoAleatorio(TipoTerreno tipo) {
    // Se ja nao houver solo livre, nao ha onde colocar (evita ciclo infinito).
    int livres = 0;
    for (int l = 0; l < linhas; l++)
        for (int co = 0; co < colunas; co++)
            if (posicoes[l][co].getTerreno().getTipo() == TipoTerreno::Solo) livres++;
    if (livres == 0) return false;

    int linha;
    int coluna;
    do {
        linha = rand() % linhas;
        coluna = rand() % colunas;
    } while (posicoes[linha][coluna].getTerreno().getTipo() != TipoTerreno::Solo);

    int quantidade = 0;
    if (tipo == TipoTerreno::DepositoFerro ||
        tipo == TipoTerreno::DepositoSilicio ||
        tipo == TipoTerreno::DepositoGelo) {
        quantidade = Settings::deposito_quantidade_min +
                     rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
    }

    posicoes[linha][coluna].setTerreno(Terreno(tipo, quantidade));
    return true;
}

bool Fabrica::criaAleatoria(int numeroLinhas, int numeroColunas) {
    if (linhas != 0) return false;
    if (numeroLinhas < 1 || numeroLinhas > Settings::fabrica_max_linhas ||
        numeroColunas < 1 || numeroColunas > Settings::fabrica_max_colunas) return false;

    linhas = numeroLinhas;
    colunas = numeroColunas;
    creditos = Settings::fabrica_creditos_iniciais;
    instante = 0;

    for (int linha = 0; linha < linhas; linha++) {
        for (int coluna = 0; coluna < colunas; coluna++) {
            posicoes[linha][coluna].setTerreno(Terreno());
        }
    }

    // Em fabricas pequenas coloca-se tudo o que couber; o resto e contado.
    terrenosNaoColocados = 0;
    for (int i = 0; i < Settings::fabrica_num_crateras; i++)
        if (!colocaTerrenoAleatorio(TipoTerreno::Cratera)) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_ferro; i++)
        if (!colocaTerrenoAleatorio(TipoTerreno::DepositoFerro)) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_silicio; i++)
        if (!colocaTerrenoAleatorio(TipoTerreno::DepositoSilicio)) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_gelo; i++)
        if (!colocaTerrenoAleatorio(TipoTerreno::DepositoGelo)) terrenosNaoColocados++;

    resumoUltimoInstante = "Fabrica criada.";
    return true;
}

bool Fabrica::carregaMapa(const std::string& nomeFicheiro, std::string& erro) {
    if (linhas != 0) { erro = "a fabrica ja foi criada."; return false; }

    std::ifstream ficheiro(nomeFicheiro.c_str());
    if (!ficheiro) { erro = "nao foi possivel abrir o ficheiro " + nomeFicheiro + "."; return false; }

    std::string primeiraLinha;
    if (!std::getline(ficheiro, primeiraLinha)) { erro = "o ficheiro esta vazio."; return false; }
    std::istringstream dimensoes(primeiraLinha);
    int novasLinhas = 0;
    int novasColunas = 0;
    std::string extra;
    if (!(dimensoes >> novasLinhas >> novasColunas) || (dimensoes >> extra)) {
        erro = "a primeira linha deve conter apenas o numero de linhas e o numero de colunas.";
        return false;
    }

    if (novasLinhas < 1 || novasLinhas > Settings::fabrica_max_linhas ||
        novasColunas < 1 || novasColunas > Settings::fabrica_max_colunas) {
        erro = "as dimensoes do mapa tem de estar entre 1 e " + std::to_string(Settings::fabrica_max_linhas) + ".";
        return false;
    }

    // Primeira leitura: validar o ficheiro sem alterar a fabrica.
    for (int linha = 0; linha < novasLinhas; linha++) {
        std::string texto;
        if (!std::getline(ficheiro, texto)) {
            erro = "o mapa tem menos linhas do que as indicadas.";
            return false;
        }
        if (texto.size() > 0 && texto[texto.size() - 1] == '\r')
            texto.erase(texto.size() - 1, 1);
        if (static_cast<int>(texto.size()) != novasColunas) {
            erro = "a linha " + std::to_string(linha + 1) + " do mapa nao tem " + std::to_string(novasColunas) + " caracteres.";
            return false;
        }

        for (int coluna = 0; coluna < novasColunas; coluna++) {
            char simbolo = texto[coluna];
            if (simbolo != '.' && simbolo != '#' && simbolo != '%' &&
                simbolo != '$' && simbolo != '~') {
                erro = "simbolo invalido na linha " + std::to_string(linha + 1) + " do mapa.";
                return false;
            }
        }
    }

    // Nao sao aceites linhas adicionais com conteudo depois do mapa.
    std::string linhaExtra;
    while (std::getline(ficheiro, linhaExtra)) {
        if (linhaExtra.size() > 0 && linhaExtra != "\r") {
            erro = "o ficheiro tem linhas a mais depois do mapa.";
            return false;
        }
    }

    // Segunda leitura: o formato ja foi validado, por isso podemos preencher a grelha.
    ficheiro.clear();
    ficheiro.seekg(0);
    std::getline(ficheiro, primeiraLinha);

    linhas = novasLinhas;
    colunas = novasColunas;
    creditos = Settings::fabrica_creditos_iniciais;
    instante = 0;

    for (int linha = 0; linha < linhas; linha++) {
        std::string texto;
        std::getline(ficheiro, texto);
        if (texto.size() > 0 && texto[texto.size() - 1] == '\r')
            texto.erase(texto.size() - 1, 1);

        for (int coluna = 0; coluna < colunas; coluna++) {
            char simbolo = texto[coluna];
            int quantidade = 0;
            TipoTerreno tipo = TipoTerreno::Solo;

            if (simbolo == '#') tipo = TipoTerreno::Cratera;
            else if (simbolo == '%') tipo = TipoTerreno::DepositoFerro;
            else if (simbolo == '$') tipo = TipoTerreno::DepositoSilicio;
            else if (simbolo == '~') tipo = TipoTerreno::DepositoGelo;

            if (tipo == TipoTerreno::DepositoFerro ||
                tipo == TipoTerreno::DepositoSilicio ||
                tipo == TipoTerreno::DepositoGelo) {
                quantidade = Settings::deposito_quantidade_min +
                             rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
            }
            posicoes[linha][coluna].setTerreno(Terreno(tipo, quantidade));
        }
    }

    resumoUltimoInstante = "Mapa carregado.";
    return true;
}

void Fabrica::desenha(Ecra& ecra) const {
    if (linhas == 0 || colunas == 0) return;

    ecra.limpa();
    ecra.escreve(0, 0, "SIMULADOR DE FABRICA EM MARTE");

    int topo = 2;
    int larguraFabrica = colunas + 6;
    int alturaFabrica = linhas + 3;
    ecra.moldura(topo, 0, alturaFabrica, larguraFabrica);

    for (int coluna = 0; coluna < colunas; coluna++) {
        ecra.escreve(topo + 1, 4 + coluna, static_cast<char>('A' + coluna));
    }

    for (int linha = 0; linha < linhas; linha++) {
        ecra.escreve(topo + 2 + linha, 2, static_cast<char>('A' + linha));
        for (int coluna = 0; coluna < colunas; coluna++) {
            ecra.escreve(topo + 2 + linha, 4 + coluna, posicoes[linha][coluna].getSimbolo());
        }
    }

    int painelColuna = colunas + 8;
    ecra.moldura(topo, painelColuna, 12, 40);
    ecra.escreve(topo + 1, painelColuna + 2, "ESTADO DA FABRICA");
    ecra.escreve(topo + 3, painelColuna + 2, "Instante: " + std::to_string(instante));
    ecra.escreve(topo + 4, painelColuna + 2, "Creditos: " + std::to_string(creditos));
    ecra.escreve(topo + 5, painelColuna + 2, "Maquinas: " + std::to_string(contaMaquinas()));
    ecra.escreve(topo + 6, painelColuna + 2, "Engenheiros: " + std::to_string(engenheiros));
    ecra.escreve(topo + 8, painelColuna + 2, "No ultimo instante:");
    ecra.escreve(topo + 9, painelColuna + 2, resumoUltimoInstante);
}

std::string Fabrica::consultaPosicao(int linha, int coluna) const {
    if (!coordenadaValida(linha, coluna)) return "Posicao fora dos limites.";
    std::string texto = "Posicao: ";
    texto += static_cast<char>('a' + linha);
    texto += static_cast<char>('a' + coluna);
    texto += "\nTerreno: ";
    texto += posicoes[linha][coluna].getTerreno().getDescricao();
    Maquina* maquina = posicoes[linha][coluna].getMaquina();
    if (maquina != nullptr) {
        texto += "\n";
        texto += maquina->getDescricao();
    } else {
        texto += "\nMaquina: nenhuma";
    }
    return texto;
}

Maquina* Fabrica::criaMaquina(char tipo, char direcao, int linha, int coluna) const {
    if (tipo == 'p') return new Perfuradora(direcao, linha, coluna);
    if (tipo == 't') return new Transportador(direcao, linha, coluna);
    if (tipo == 'r') return new Refinaria(direcao, linha, coluna);
    if (tipo == 'o') return new Oficina(direcao, linha, coluna);
    if (tipo == 's') return new Silo(direcao, linha, coluna);
    if (tipo == 'l') return new Lancador(direcao, linha, coluna);
    return nullptr;
}

bool Fabrica::compraMaquina(char tipo, int linha, int coluna, char direcao, std::string& erro) {
    if (!coordenadaValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    if (posicoes[linha][coluna].getTerreno().getTipo() == TipoTerreno::Cratera) {
        erro = "nao e possivel colocar maquinas numa cratera.";
        return false;
    }
    if (posicoes[linha][coluna].getMaquina() != nullptr) { erro = "a posicao ja esta ocupada por uma maquina."; return false; }

    Maquina* novaMaquina = criaMaquina(tipo, direcao, linha, coluna);
    if (novaMaquina == nullptr) { erro = "tipo de maquina desconhecido (use p, t, r, o, s ou l)."; return false; }

    if (creditos < novaMaquina->getCusto()) {
        erro = "creditos insuficientes: a maquina custa " + std::to_string(novaMaquina->getCusto()) +
               " e a fabrica tem " + std::to_string(creditos) + ".";
        delete novaMaquina;
        return false;
    }

    posicoes[linha][coluna].setMaquina(novaMaquina);
    creditos -= novaMaquina->getCusto();
    return true;
}

bool Fabrica::vendeMaquina(int linha, int coluna, std::string& erro) {
    if (!coordenadaValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = posicoes[linha][coluna].getMaquina();
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }
    creditos += maquina->getCusto() * Settings::maquina_percentagem_venda / 100;
    delete maquina;
    posicoes[linha][coluna].setMaquina(nullptr);
    return true;
}

bool Fabrica::rodaMaquina(int linha, int coluna, char direcao, std::string& erro) {
    if (!coordenadaValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = posicoes[linha][coluna].getMaquina();
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }
    maquina->setDirecao(direcao);
    return true;
}

void Fabrica::avancaInstante() {
    // Primeiro todas as maquinas registam o conteudo que ja tinham no inicio.
    for (int linha = 0; linha < linhas; linha++) {
        for (int coluna = 0; coluna < colunas; coluna++) {
            Maquina* maquina = posicoes[linha][coluna].getMaquina();
            if (maquina != nullptr) maquina->preparaInstante();
        }
    }
    // Depois atuam. Um item recebido neste instante so pode sair no proximo.
    for (int linha = 0; linha < linhas; linha++) {
        for (int coluna = 0; coluna < colunas; coluna++) {
            Maquina* maquina = posicoes[linha][coluna].getMaquina();
            if (maquina != nullptr) maquina->atua(*this);
        }
    }
    instante++;
    resumoUltimoInstante = "Instante avancado.";
}

Maquina* Fabrica::getMaquina(int linha, int coluna) const {
    if (!coordenadaValida(linha, coluna)) return nullptr;
    return posicoes[linha][coluna].getMaquina();
}

int Fabrica::contaMaquinas() const {
    int total = 0;
    for (int linha = 0; linha < linhas; linha++)
        for (int coluna = 0; coluna < colunas; coluna++)
            if (posicoes[linha][coluna].getMaquina() != nullptr) total++;
    return total;
}

void Fabrica::mostraEstado() const {
    std::cout << "Instante: " << instante << "\n";
    std::cout << "Creditos: " << creditos << "\n";
    std::cout << "Numero de maquinas: " << contaMaquinas() << "\n";
    std::cout << "Numero de engenheiros: " << engenheiros << "\n";

    std::cout << "\nMaquinas instaladas:\n";
    if (contaMaquinas() == 0) {
        std::cout << "Nenhuma maquina instalada.\n";
    }

    for (int linha = 0; linha < linhas; linha++) {
        for (int coluna = 0; coluna < colunas; coluna++) {
            Maquina* maquina = posicoes[linha][coluna].getMaquina();
            if (maquina != nullptr) {
                std::cout << "\nTipo: " << maquina->getNome() << "\n";
                std::cout << "Posicao: " << static_cast<char>('a' + linha)
                          << static_cast<char>('a' + coluna) << "\n";
                std::cout << "Direcao de saida: " << maquina->getNomeDirecao() << "\n";
                std::cout << "Engenheiros associados: 0\n";
                std::cout << "Conteudo: " << maquina->getResumoConteudo() << "\n";
                std::cout << "Custo de compra: " << maquina->getCusto() << " creditos\n";
            }
        }
    }

    std::cout << "\nEngenheiros contratados (numero, nome e associacao):\n";
    if (engenheiros == 0) {
        std::cout << "Nenhum engenheiro contratado.\n";
    }

    std::cout << "\nTotal de itens enviados para a Terra desde o inicio:\n";
    std::cout << "Minerio de ferro (f): " << enviadosFerro << "\n";
    std::cout << "Silicio bruto (s): " << enviadosSilicioBruto << "\n";
    std::cout << "Gelo (g): " << enviadosGelo << "\n";
    std::cout << "Placa de ferro (p): " << enviadasPlacasFerro << "\n";
    std::cout << "Silicio puro (i): " << enviadoSilicioPuro << "\n";
    std::cout << "Agua (a): " << enviadaAgua << "\n";
    std::cout << "Kit de habitat (k): " << enviadosKits << "\n";
}

void Fabrica::registaEnvio(char item) {
    if (item == 'f') enviadosFerro++;
    else if (item == 's') enviadosSilicioBruto++;
    else if (item == 'g') enviadosGelo++;
    else if (item == 'p') enviadasPlacasFerro++;
    else if (item == 'i') enviadoSilicioPuro++;
    else if (item == 'a') enviadaAgua++;
    else if (item == 'k') enviadosKits++;
}

void Fabrica::mostraPosicoes(int linha, int coluna, int raio) const {
    int inicioLinha = 0;
    int fimLinha = linhas - 1;
    int inicioColuna = 0;
    int fimColuna = colunas - 1;

    if (raio < linha) inicioLinha = linha - raio;
    if (raio < linhas - 1 - linha) fimLinha = linha + raio;
    if (raio < coluna) inicioColuna = coluna - raio;
    if (raio < colunas - 1 - coluna) fimColuna = coluna + raio;

    for (int l = inicioLinha; l <= fimLinha; l++) {
        for (int c = inicioColuna; c <= fimColuna; c++) {
            std::cout << "\n" << consultaPosicao(l, c) << "\n";
        }
    }
}

int Fabrica::getLinhas() const { return linhas; }
int Fabrica::getColunas() const { return colunas; }
int Fabrica::getCreditos() const { return creditos; }
int Fabrica::getInstante() const { return instante; }
int Fabrica::getTerrenosNaoColocados() const { return terrenosNaoColocados; }
