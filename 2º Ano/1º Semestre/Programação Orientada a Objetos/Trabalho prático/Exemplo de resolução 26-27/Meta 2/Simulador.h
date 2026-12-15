#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Comando.h"
#include "Ecra.h"
#include "Fabrica.h"

#include <string>

class Simulador {
private:
    static const int numComandos = 17;
    static const int maxExecutaAninhado = 5;

    Ecra ecra;
    Fabrica fabrica;
    bool fabricaCriada;
    bool emExecucao;
    int profundidadeExecuta;
    Comando* comandos[numComandos];

    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;

    Comando* procuraComando(const std::string& nome) const;
    void processaLinha(const std::string& linha);
    void atualizaEcra();

public:
    Simulador();
    ~Simulador();

    void executar();
    bool criaFabrica(int linhas, int colunas);
    bool carregaFabrica(const std::string& nomeFicheiro, std::string& erro);
    bool compra(char tipo, const std::string& coordenada, char direcao, std::string& erro);
    bool vende(const std::string& coordenada, std::string& erro);
    bool roda(const std::string& coordenada, char direcao, std::string& erro);
    bool avanca(int numeroInstantes);
    bool mostraPosicao(int linha, int coluna, int raio) const;
    bool temFabrica() const;
    bool coordenadaDentroFabrica(const std::string& coordenada) const;
    void mostraEstado() const;
    bool mostraAjuda(const std::string& nomeComando) const;
    bool executaFicheiro(const std::string& nomeFicheiro);
    void encerra();
};

#endif
