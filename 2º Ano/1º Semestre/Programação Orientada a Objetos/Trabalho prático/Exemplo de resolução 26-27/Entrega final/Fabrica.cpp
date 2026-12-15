#include "Fabrica.h"
#include "Ecra.h"
#include "Item.h"

#include "Solo.h"
#include "Cratera.h"
#include "DepositoFerro.h"
#include "DepositoSilicio.h"
#include "DepositoGelo.h"

#include "Perfuradora.h"
#include "Transportador.h"
#include "Refinaria.h"
#include "Oficina.h"
#include "Silo.h"
#include "Lancador.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

// =====================================================================
// Construcao, copia e destruicao
// =====================================================================

Fabrica::Fabrica()
    : linhas(0), colunas(0), creditos(Settings::fabrica_creditos_iniciais),
      instante(0), terrenosNaoColocados(0), proximoIdEngenheiro(1),
      enviadosMinerioFerro(0), enviadosSilicioBruto(0), enviadosGelo(0),
      enviadasPlacasFerro(0), enviadoSilicioPuro(0), enviadaAgua(0), enviadosKits(0) {
    for (int l = 0; l < Settings::fabrica_max_linhas; l++) {
        for (int c = 0; c < Settings::fabrica_max_colunas; c++) {
            terrenos[l][c] = nullptr;
            maquinas[l][c] = nullptr;
        }
    }
}

Fabrica::Fabrica(const Fabrica& outra) {
    copia(outra);
}

Fabrica& Fabrica::operator=(const Fabrica& outra) {
    if (this == &outra) return *this;
    liberta();
    copia(outra);
    return *this;
}

Fabrica::~Fabrica() {
    liberta();
}

// Copia profunda: cada terreno e cada maquina sao duplicados (duplica e virtual,
// por isso e criado um objeto do tipo certo). Os engenheiros sao copiados mas
// ficam livres: a associacao engenheiros-maquinas nao e copiada.
void Fabrica::copia(const Fabrica& outra) {
    linhas = outra.linhas;
    colunas = outra.colunas;
    creditos = outra.creditos;
    instante = outra.instante;
    terrenosNaoColocados = outra.terrenosNaoColocados;
    proximoIdEngenheiro = outra.proximoIdEngenheiro;
    eventos = outra.eventos;

    enviadosMinerioFerro = outra.enviadosMinerioFerro;
    enviadosSilicioBruto = outra.enviadosSilicioBruto;
    enviadosGelo = outra.enviadosGelo;
    enviadasPlacasFerro = outra.enviadasPlacasFerro;
    enviadoSilicioPuro = outra.enviadoSilicioPuro;
    enviadaAgua = outra.enviadaAgua;
    enviadosKits = outra.enviadosKits;

    for (int l = 0; l < Settings::fabrica_max_linhas; l++) {
        for (int c = 0; c < Settings::fabrica_max_colunas; c++) {
            terrenos[l][c] = nullptr;
            maquinas[l][c] = nullptr;
            if (outra.terrenos[l][c] != nullptr) terrenos[l][c] = outra.terrenos[l][c]->duplica();
            if (outra.maquinas[l][c] != nullptr) maquinas[l][c] = outra.maquinas[l][c]->duplica();
        }
    }

    engenheiros = outra.engenheiros;
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        engenheiros[i].liberta();
    }
}

// Liberta toda a memoria dinamica (terrenos e maquinas, com os seus itens).
void Fabrica::liberta() {
    for (int l = 0; l < Settings::fabrica_max_linhas; l++) {
        for (int c = 0; c < Settings::fabrica_max_colunas; c++) {
            delete terrenos[l][c];
            delete maquinas[l][c];
            terrenos[l][c] = nullptr;
            maquinas[l][c] = nullptr;
        }
    }
}

// =====================================================================
// Funcoes auxiliares
// =====================================================================

bool Fabrica::posicaoValida(int linha, int coluna) const {
    return linha >= 0 && linha < linhas && coluna >= 0 && coluna < colunas;
}

std::string Fabrica::nomePosicao(int linha, int coluna) {
    std::string texto;
    texto += static_cast<char>('a' + linha);
    texto += static_cast<char>('a' + coluna);
    return texto;
}

// Cria o terreno correspondente a um simbolo do mapa (nullptr se for invalido).
Terreno* Fabrica::criaTerreno(char simbolo) {
    if (simbolo == '.') return new Solo();
    if (simbolo == '#') return new Cratera();
    if (simbolo == '%') return new DepositoFerro();
    if (simbolo == '$') return new DepositoSilicio();
    if (simbolo == '~') return new DepositoGelo();
    return nullptr;
}

Maquina* Fabrica::criaMaquina(char tipo, char direcao, int linha, int coluna) {
    if (tipo == 'p') return new Perfuradora(direcao, linha, coluna);
    if (tipo == 't') return new Transportador(direcao, linha, coluna);
    if (tipo == 'r') return new Refinaria(direcao, linha, coluna);
    if (tipo == 'o') return new Oficina(direcao, linha, coluna);
    if (tipo == 's') return new Silo(direcao, linha, coluna);
    if (tipo == 'l') return new Lancador(direcao, linha, coluna);
    return nullptr;
}

// Coloca um terreno numa posicao aleatoria que ainda seja solo.
bool Fabrica::colocaTerrenoAleatorio(char simbolo) {
    // Se ja nao houver solo livre, nao ha onde colocar (evita ciclo infinito).
    int livres = 0;
    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            if (terrenos[l][c]->getSimbolo() == ' ') livres++;
    if (livres == 0) return false;

    int linha;
    int coluna;
    do {
        linha = rand() % linhas;
        coluna = rand() % colunas;
    } while (terrenos[linha][coluna]->getSimbolo() != ' ');

    delete terrenos[linha][coluna];
    terrenos[linha][coluna] = criaTerreno(simbolo);
    return true;
}

int Fabrica::procuraEngenheiro(int id) const {
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        if (engenheiros[i].getId() == id) return i;
    }
    return -1;
}

void Fabrica::libertaEngenheirosDe(const Maquina* maquina) {
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        if (engenheiros[i].getMaquina() == maquina) engenheiros[i].liberta();
    }
}

int Fabrica::contaEngenheiros(const Maquina* maquina) const {
    int total = 0;
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        if (engenheiros[i].getMaquina() == maquina) total++;
    }
    return total;
}

std::string Fabrica::descreveEngenheirosDe(const Maquina* maquina) const {
    std::string texto;
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        if (engenheiros[i].getMaquina() == maquina) {
            if (!texto.empty()) texto += ", ";
            texto += std::to_string(engenheiros[i].getId()) + " (" + engenheiros[i].getNome() + ")";
        }
    }
    if (texto.empty()) return "nenhum";
    return texto;
}

// Se os creditos ficarem a 0 ou abaixo, todos os engenheiros abandonam a fabrica.
void Fabrica::verificaCreditos() {
    if (creditos <= 0 && !engenheiros.empty()) {
        engenheiros.clear();
        registaEvento("os engenheiros abandonaram a fabrica");
    }
}

// =====================================================================
// Criacao da fabrica
// =====================================================================

bool Fabrica::criaAleatoria(int numeroLinhas, int numeroColunas) {
    if (linhas != 0) return false;
    if (numeroLinhas < 1 || numeroLinhas > Settings::fabrica_max_linhas ||
        numeroColunas < 1 || numeroColunas > Settings::fabrica_max_colunas) return false;

    linhas = numeroLinhas;
    colunas = numeroColunas;

    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            terrenos[l][c] = new Solo();

    // Em fabricas pequenas coloca-se tudo o que couber; o resto e contado.
    terrenosNaoColocados = 0;
    for (int i = 0; i < Settings::fabrica_num_crateras; i++)
        if (!colocaTerrenoAleatorio('#')) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_ferro; i++)
        if (!colocaTerrenoAleatorio('%')) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_silicio; i++)
        if (!colocaTerrenoAleatorio('$')) terrenosNaoColocados++;
    for (int i = 0; i < Settings::fabrica_num_depositos_gelo; i++)
        if (!colocaTerrenoAleatorio('~')) terrenosNaoColocados++;

    registaEvento("fabrica criada");
    return true;
}

bool Fabrica::carregaMapa(const std::string& nomeFicheiro, std::string& erro) {
    if (linhas != 0) { erro = "a fabrica ja foi criada."; return false; }

    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro) { erro = "nao foi possivel abrir o ficheiro " + nomeFicheiro + "."; return false; }

    // Primeira linha: numero de linhas e de colunas.
    std::string primeiraLinha;
    if (!std::getline(ficheiro, primeiraLinha)) { erro = "o ficheiro esta vazio."; return false; }
    std::istringstream dimensoes(primeiraLinha);
    int novasLinhas = 0;
    int novasColunas = 0;
    std::string extra;
    if (!(dimensoes >> novasLinhas >> novasColunas) || (dimensoes >> extra)) {
        erro = "a primeira linha deve ter apenas o numero de linhas e de colunas.";
        return false;
    }
    if (novasLinhas < 1 || novasLinhas > Settings::fabrica_max_linhas ||
        novasColunas < 1 || novasColunas > Settings::fabrica_max_colunas) {
        erro = "as dimensoes do mapa tem de estar entre 1 e " + std::to_string(Settings::fabrica_max_linhas) + ".";
        return false;
    }

    // Le e valida todas as linhas do mapa antes de alterar a fabrica.
    std::string mapa[Settings::fabrica_max_linhas];
    for (int l = 0; l < novasLinhas; l++) {
        if (!std::getline(ficheiro, mapa[l])) {
            erro = "o mapa tem menos linhas do que as indicadas.";
            return false;
        }
        // Ficheiros feitos em Windows terminam as linhas com '\r'.
        if (!mapa[l].empty() && mapa[l].back() == '\r') mapa[l].pop_back();

        if (static_cast<int>(mapa[l].size()) != novasColunas) {
            erro = "a linha " + std::to_string(l + 1) + " do mapa nao tem " +
                   std::to_string(novasColunas) + " caracteres.";
            return false;
        }
        for (int c = 0; c < novasColunas; c++) {
            char simbolo = mapa[l][c];
            if (simbolo != '.' && simbolo != '#' && simbolo != '%' && simbolo != '$' && simbolo != '~') {
                erro = "simbolo invalido na linha " + std::to_string(l + 1) + " do mapa.";
                return false;
            }
        }
    }

    // Nao sao aceites linhas com conteudo depois do mapa.
    std::string linhaExtra;
    while (std::getline(ficheiro, linhaExtra)) {
        if (!linhaExtra.empty() && linhaExtra != "\r") {
            erro = "o ficheiro tem linhas a mais depois do mapa.";
            return false;
        }
    }

    // O ficheiro esta correto: cria os terrenos.
    linhas = novasLinhas;
    colunas = novasColunas;
    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            terrenos[l][c] = criaTerreno(mapa[l][c]);

    registaEvento("mapa carregado");
    return true;
}

// =====================================================================
// Apresentacao
// =====================================================================

void Fabrica::desenha(Ecra& ecra) const {
    if (linhas == 0) return;

    ecra.limpa();
    ecra.escreve(0, 0, "SIMULADOR DE FABRICA EM MARTE");

    // Area da fabrica com moldura e regua (letras maiusculas).
    int topo = 2;
    int alturaFabrica = linhas + 3;
    ecra.moldura(topo, 0, alturaFabrica, colunas + 6);

    for (int c = 0; c < colunas; c++) {
        ecra.escreve(topo + 1, 4 + c, static_cast<char>('A' + c));
    }
    for (int l = 0; l < linhas; l++) {
        ecra.escreve(topo + 2 + l, 2, static_cast<char>('A' + l));
        for (int c = 0; c < colunas; c++) {
            // Se houver maquina mostra-se a maquina; senao, o terreno.
            char simbolo = terrenos[l][c]->getSimbolo();
            if (maquinas[l][c] != nullptr) simbolo = maquinas[l][c]->getSimbolo();
            ecra.escreve(topo + 2 + l, 4 + c, simbolo);
        }
    }

    // Painel de estado ao lado da fabrica.
    int painelColuna = colunas + 8;
    int painelLargura = 40;
    int painelAltura = alturaFabrica;
    if (painelAltura < 20) painelAltura = 20;
    int larguraTexto = painelLargura - 4;

    ecra.moldura(topo, painelColuna, painelAltura, painelLargura);
    ecra.escreve(topo + 1, painelColuna + 2, "ESTADO DA FABRICA");
    ecra.escreve(topo + 3, painelColuna + 2, "Instante: " + std::to_string(instante));
    ecra.escreve(topo + 4, painelColuna + 2, "Creditos: " + std::to_string(creditos));
    ecra.escreve(topo + 5, painelColuna + 2, "Maquinas: " + std::to_string(contaMaquinas()));
    ecra.escreve(topo + 6, painelColuna + 2, "Engenheiros: " + std::to_string(engenheiros.size()));
    ecra.escreve(topo + 8, painelColuna + 2, "No ultimo instante:");

    // Escreve os eventos que couberem; se nao couberem todos, indica quantos faltam.
    int primeiraLinhaEventos = topo + 9;
    int linhasDisponiveis = painelAltura - 10;
    int numEventos = static_cast<int>(eventos.size());
    int aMostrar = numEventos;
    if (numEventos > linhasDisponiveis) aMostrar = linhasDisponiveis - 1;

    for (int i = 0; i < aMostrar; i++) {
        ecra.escreve(primeiraLinhaEventos + i, painelColuna + 2, eventos[i].substr(0, larguraTexto));
    }
    if (aMostrar < numEventos) {
        ecra.escreve(primeiraLinhaEventos + aMostrar, painelColuna + 2,
                     "... e mais " + std::to_string(numEventos - aMostrar));
    }
}

void Fabrica::mostraEstado() const {
    std::cout << "Instante: " << instante << "\n";
    std::cout << "Creditos: " << creditos << "\n";

    std::cout << "\nMaquinas (" << contaMaquinas() << "):\n";
    if (contaMaquinas() == 0) std::cout << "  nenhuma\n";
    for (int l = 0; l < linhas; l++) {
        for (int c = 0; c < colunas; c++) {
            Maquina* maquina = maquinas[l][c];
            if (maquina != nullptr) {
                std::cout << "  " << maquina->getNome() << " em " << nomePosicao(l, c)
                          << " | direcao: " << maquina->getNomeDirecao()
                          << " | engenheiros: " << descreveEngenheirosDe(maquina)
                          << " | conteudo: " << maquina->getConteudo() << "\n";
            }
        }
    }

    std::cout << "\nEngenheiros (" << engenheiros.size() << "):\n";
    if (engenheiros.empty()) std::cout << "  nenhum\n";
    for (int i = 0; i < static_cast<int>(engenheiros.size()); i++) {
        std::cout << "  " << engenheiros[i].getId() << " - " << engenheiros[i].getNome() << ": ";
        if (engenheiros[i].estaLivre()) {
            std::cout << "livre\n";
        } else {
            Maquina* maquina = engenheiros[i].getMaquina();
            std::cout << "associado a " << maquina->getNome() << " em " << maquina->getPosicaoTexto() << "\n";
        }
    }

    std::cout << "\nItens enviados para a Terra desde o inicio:\n";
    std::cout << "  Minerio de ferro (f): " << enviadosMinerioFerro << "\n";
    std::cout << "  Silicio bruto (s): " << enviadosSilicioBruto << "\n";
    std::cout << "  Gelo (g): " << enviadosGelo << "\n";
    std::cout << "  Placa de ferro (p): " << enviadasPlacasFerro << "\n";
    std::cout << "  Silicio puro (i): " << enviadoSilicioPuro << "\n";
    std::cout << "  Agua (a): " << enviadaAgua << "\n";
    std::cout << "  Kit de habitat (k): " << enviadosKits << "\n";
}

std::string Fabrica::consultaPosicao(int linha, int coluna) const {
    std::string texto = "Posicao " + nomePosicao(linha, coluna);
    texto += "\n  Terreno: " + terrenos[linha][coluna]->getDescricao();

    Maquina* maquina = maquinas[linha][coluna];
    if (maquina == nullptr) {
        texto += "\n  Maquina: nenhuma";
        return texto;
    }

    texto += "\n  Maquina: " + maquina->getNome();
    texto += "\n  Direcao de saida: " + maquina->getNomeDirecao();
    texto += "\n  Custo de compra: " + std::to_string(maquina->getCusto()) + " creditos";
    texto += "\n  Engenheiros associados: " + descreveEngenheirosDe(maquina);
    texto += "\n  Conteudo: " + maquina->getConteudo();

    // Detalhes especificos de cada tipo de maquina (uma ou mais linhas).
    std::string detalhes = maquina->getDetalhes(*this);
    if (!detalhes.empty()) {
        std::istringstream linhasDetalhes(detalhes);
        std::string linhaDetalhe;
        while (std::getline(linhasDetalhes, linhaDetalhe)) {
            texto += "\n  " + linhaDetalhe;
        }
    }
    return texto;
}

// Mostra todas as posicoes dentro do quadrado de raio n centrado em (linha, coluna).
void Fabrica::mostraPosicoes(int linha, int coluna, int raio) const {
    for (int l = linha - raio; l <= linha + raio; l++) {
        for (int c = coluna - raio; c <= coluna + raio; c++) {
            if (posicaoValida(l, c)) {
                std::cout << consultaPosicao(l, c) << "\n";
            }
        }
    }
}

// =====================================================================
// Maquinas
// =====================================================================

bool Fabrica::compraMaquina(char tipo, int linha, int coluna, char direcao, std::string& erro) {
    if (!posicaoValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    if (!terrenos[linha][coluna]->aceitaMaquina()) { erro = "nao e possivel colocar maquinas numa cratera."; return false; }
    if (maquinas[linha][coluna] != nullptr) { erro = "a posicao ja esta ocupada por uma maquina."; return false; }

    Maquina* nova = criaMaquina(tipo, direcao, linha, coluna);
    if (nova == nullptr) { erro = "tipo de maquina desconhecido."; return false; }

    if (creditos < nova->getCusto()) {
        erro = "creditos insuficientes (custa " + std::to_string(nova->getCusto()) +
               ", ha " + std::to_string(creditos) + ").";
        delete nova;
        return false;
    }

    maquinas[linha][coluna] = nova;
    creditos -= nova->getCusto();
    verificaCreditos();
    return true;
}

bool Fabrica::vendeMaquina(int linha, int coluna, std::string& erro) {
    if (!posicaoValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = maquinas[linha][coluna];
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }

    // Os engenheiros da maquina ficam livres; os itens la dentro perdem-se (delete).
    libertaEngenheirosDe(maquina);
    creditos += maquina->getCusto() * Settings::maquina_percentagem_venda / 100;
    delete maquina;
    maquinas[linha][coluna] = nullptr;
    return true;
}

bool Fabrica::rodaMaquina(int linha, int coluna, char direcao, std::string& erro) {
    if (!posicaoValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = maquinas[linha][coluna];
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }
    maquina->setDirecao(direcao);
    return true;
}

bool Fabrica::melhoraMaquina(int linha, int coluna, std::string& erro) {
    if (!posicaoValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = maquinas[linha][coluna];
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }

    // Cada maquina sabe se pode ser melhorada e quanto custa (0 = nao pode).
    int custo = maquina->getCustoMelhoria();
    if (custo == 0) { erro = "esta maquina nao pode ser melhorada (ou ja esta no maximo)."; return false; }
    if (creditos < custo) {
        erro = "creditos insuficientes (custa " + std::to_string(custo) + ", ha " + std::to_string(creditos) + ").";
        return false;
    }

    creditos -= custo;
    maquina->melhora();
    verificaCreditos();
    return true;
}

// =====================================================================
// Engenheiros
// =====================================================================

bool Fabrica::contrataEngenheiro(const std::string& nome, int& id, std::string& erro) {
    if (creditos < Settings::engenheiro_custo_contratacao) {
        erro = "creditos insuficientes (custa " + std::to_string(Settings::engenheiro_custo_contratacao) +
               ", ha " + std::to_string(creditos) + ").";
        return false;
    }

    id = proximoIdEngenheiro;
    proximoIdEngenheiro++;
    engenheiros.push_back(Engenheiro(id, nome));
    creditos -= Settings::engenheiro_custo_contratacao;
    verificaCreditos();
    return true;
}

bool Fabrica::atribuiEngenheiro(int id, int linha, int coluna, std::string& erro) {
    int indice = procuraEngenheiro(id);
    if (indice == -1) { erro = "nao existe o engenheiro " + std::to_string(id) + "."; return false; }
    if (!posicaoValida(linha, coluna)) { erro = "a posicao esta fora da fabrica."; return false; }
    Maquina* maquina = maquinas[linha][coluna];
    if (maquina == nullptr) { erro = "nao existe nenhuma maquina nessa posicao."; return false; }

    // Se estava noutra maquina, deixa de estar (cada engenheiro so tem uma maquina).
    engenheiros[indice].atribui(maquina);
    return true;
}

bool Fabrica::despedeEngenheiro(int id, std::string& erro) {
    int indice = procuraEngenheiro(id);
    if (indice == -1) { erro = "nao existe o engenheiro " + std::to_string(id) + "."; return false; }
    engenheiros.erase(engenheiros.begin() + indice);
    return true;
}

// =====================================================================
// Tempo
// =====================================================================

void Fabrica::avancaInstante() {
    eventos.clear();

    // 1) Cada maquina regista o que ja tinha no inicio do instante.
    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            if (maquinas[l][c] != nullptr) maquinas[l][c]->preparaInstante();

    // 2) Cada maquina atua (polimorfismo: cada tipo faz a sua funcao).
    //    Um item recebido neste instante so volta a sair no proximo.
    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            if (maquinas[l][c] != nullptr) maquinas[l][c]->atua(*this);

    // 3) Pagamento dos salarios dos engenheiros.
    if (!engenheiros.empty()) {
        int total = static_cast<int>(engenheiros.size()) * Settings::engenheiro_salario;
        creditos -= total;
        registaEvento("salarios pagos: -" + std::to_string(total) + " creditos");
    }

    instante++;
    verificaCreditos();

    if (eventos.empty()) registaEvento("nada a assinalar");
}

// =====================================================================
// Funcoes usadas pelas maquinas
// =====================================================================

Maquina* Fabrica::getMaquina(int linha, int coluna) const {
    if (!posicaoValida(linha, coluna)) return nullptr;
    return maquinas[linha][coluna];
}

// Retira uma unidade do terreno (so os depositos tem algo para dar).
// Quando o deposito esgota, a posicao passa a ser solo.
Item* Fabrica::extraiMateria(int linha, int coluna) {
    if (!posicaoValida(linha, coluna)) return nullptr;

    Item* extraido = terrenos[linha][coluna]->extrai();
    if (terrenos[linha][coluna]->estaEsgotado()) {
        delete terrenos[linha][coluna];
        terrenos[linha][coluna] = new Solo();
        registaEvento("deposito esgotado em " + nomePosicao(linha, coluna));
    }
    return extraido;
}

void Fabrica::registaEvento(const std::string& texto) {
    eventos.push_back(texto);
}

// Um item enviado para a Terra: soma o valor aos creditos e conta o envio.
void Fabrica::registaVenda(const Item& item) {
    creditos += item.getValor();

    char simbolo = item.getSimbolo();
    if (simbolo == 'f') enviadosMinerioFerro++;
    else if (simbolo == 's') enviadosSilicioBruto++;
    else if (simbolo == 'g') enviadosGelo++;
    else if (simbolo == 'p') enviadasPlacasFerro++;
    else if (simbolo == 'i') enviadoSilicioPuro++;
    else if (simbolo == 'a') enviadaAgua++;
    else if (simbolo == 'k') enviadosKits++;
}

int Fabrica::contaMaquinas() const {
    int total = 0;
    for (int l = 0; l < linhas; l++)
        for (int c = 0; c < colunas; c++)
            if (maquinas[l][c] != nullptr) total++;
    return total;
}

int Fabrica::getLinhas() const { return linhas; }
int Fabrica::getColunas() const { return colunas; }
int Fabrica::getTerrenosNaoColocados() const { return terrenosNaoColocados; }
