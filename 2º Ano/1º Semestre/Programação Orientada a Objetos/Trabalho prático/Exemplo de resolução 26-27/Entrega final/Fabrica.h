#ifndef FABRICA_H
#define FABRICA_H

#include "Engenheiro.h"
#include "Settings.h"

#include <string>
#include <vector>

class Ecra;
class Item;
class Maquina;
class Terreno;

// Representa a area da fabrica e tudo o que nela existe.
// A Fabrica e a dona dos terrenos e das maquinas (criados dinamicamente por
// causa do polimorfismo), por isso tem destrutor, construtor por copia e
// operator= que fazem copia profunda.
class Fabrica {
private:
    Terreno* terrenos[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    Maquina* maquinas[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    int linhas;
    int colunas;
    int creditos;
    int instante;
    int terrenosNaoColocados;
    int proximoIdEngenheiro;
    std::vector<Engenheiro> engenheiros;
    std::vector<std::string> eventos;  // resumo do ultimo instante

    // Total de itens enviados com sucesso para a Terra, de cada tipo.
    int enviadosMinerioFerro;
    int enviadosSilicioBruto;
    int enviadosGelo;
    int enviadasPlacasFerro;
    int enviadoSilicioPuro;
    int enviadaAgua;
    int enviadosKits;

    void copia(const Fabrica& outra);
    void liberta();

    static std::string nomePosicao(int linha, int coluna);
    static Terreno* criaTerreno(char simbolo);
    static Maquina* criaMaquina(char tipo, char direcao, int linha, int coluna);
    bool colocaTerrenoAleatorio(char simbolo);

    int procuraEngenheiro(int id) const;
    void libertaEngenheirosDe(const Maquina* maquina);
    std::string descreveEngenheirosDe(const Maquina* maquina) const;
    void verificaCreditos();
    std::string consultaPosicao(int linha, int coluna) const;

public:
    Fabrica();
    Fabrica(const Fabrica& outra);
    Fabrica& operator=(const Fabrica& outra);
    ~Fabrica();

    // Criacao da fabrica
    bool criaAleatoria(int numeroLinhas, int numeroColunas);
    bool carregaMapa(const std::string& nomeFicheiro, std::string& erro);

    // Apresentacao
    void desenha(Ecra& ecra) const;
    void mostraEstado() const;
    void mostraPosicoes(int linha, int coluna, int raio) const;

    // Maquinas
    bool compraMaquina(char tipo, int linha, int coluna, char direcao, std::string& erro);
    bool vendeMaquina(int linha, int coluna, std::string& erro);
    bool rodaMaquina(int linha, int coluna, char direcao, std::string& erro);
    bool melhoraMaquina(int linha, int coluna, std::string& erro);

    // Engenheiros
    bool contrataEngenheiro(const std::string& nome, int& id, std::string& erro);
    bool atribuiEngenheiro(int id, int linha, int coluna, std::string& erro);
    bool despedeEngenheiro(int id, std::string& erro);

    // Tempo
    void avancaInstante();

    // Funcoes usadas pelas maquinas quando atuam
    Maquina* getMaquina(int linha, int coluna) const;
    Item* extraiMateria(int linha, int coluna);
    void registaEvento(const std::string& texto);
    void registaVenda(const Item& item);
    int contaEngenheiros(const Maquina* maquina) const;

    bool posicaoValida(int linha, int coluna) const;
    int contaMaquinas() const;
    int getLinhas() const;
    int getColunas() const;
    int getTerrenosNaoColocados() const;
};

#endif
