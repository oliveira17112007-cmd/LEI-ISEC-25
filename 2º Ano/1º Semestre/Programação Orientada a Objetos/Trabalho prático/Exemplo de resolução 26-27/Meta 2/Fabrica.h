#ifndef FABRICA_H
#define FABRICA_H

#include "Ecra.h"
#include "Posicao.h"
#include "Settings.h"
#include "Maquina.h"

#include <string>

class Fabrica {
private:
    Posicao posicoes[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
    int linhas;
    int colunas;
    int creditos;
    int instante;
    std::string resumoUltimoInstante;
    int engenheiros;
    int enviadosFerro;
    int enviadosSilicioBruto;
    int enviadosGelo;
    int enviadasPlacasFerro;
    int enviadoSilicioPuro;
    int enviadaAgua;
    int enviadosKits;
    int terrenosNaoColocados;

    bool colocaTerrenoAleatorio(TipoTerreno tipo);
    Maquina* criaMaquina(char tipo, char direcao, int linha, int coluna) const;
    bool coordenadaValida(int linha, int coluna) const;

public:
    Fabrica();
    ~Fabrica();

    bool criaAleatoria(int numeroLinhas, int numeroColunas);
    bool carregaMapa(const std::string& nomeFicheiro, std::string& erro);
    void desenha(Ecra& ecra) const;
    std::string consultaPosicao(int linha, int coluna) const;

    bool compraMaquina(char tipo, int linha, int coluna, char direcao, std::string& erro);
    bool vendeMaquina(int linha, int coluna, std::string& erro);
    bool rodaMaquina(int linha, int coluna, char direcao, std::string& erro);
    void avancaInstante();

    Maquina* getMaquina(int linha, int coluna) const;
    int contaMaquinas() const;
    void mostraEstado() const;
    void registaEnvio(char item);
    void mostraPosicoes(int linha, int coluna, int raio) const;

    int getLinhas() const;
    int getColunas() const;
    int getCreditos() const;
    int getInstante() const;
    int getTerrenosNaoColocados() const;
};

#endif
