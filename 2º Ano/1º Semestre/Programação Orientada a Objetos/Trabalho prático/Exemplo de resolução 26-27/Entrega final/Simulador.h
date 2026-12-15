#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "Ecra.h"
#include "Fabrica.h"

#include <map>
#include <string>

class Comando;

// Coordena o programa: le as linhas de comandos (teclado ou ficheiro),
// encontra o comando certo e executa-o. Guarda a fabrica, o ecra e as
// copias da fabrica feitas com o comando grava.
class Simulador {
private:
    static const int numComandos = 17;
    static const int maxExecutaAninhado = 5;

    Ecra ecra;
    Fabrica fabrica;
    std::map<std::string, Fabrica> copias;  // copias gravadas, por nome
    Comando* comandos[numComandos];
    bool emExecucao;
    int profundidadeExecuta;

    // O simulador nao deve ser copiado (e dono dos objetos Comando).
    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;

    Comando* procuraComando(const std::string& nome) const;
    void processaLinha(const std::string& linha);

public:
    Simulador();
    ~Simulador();

    void executar();

    Fabrica& getFabrica();
    bool temFabrica() const;
    void atualizaEcra();

    void mostraAjuda(const std::string& nomeComando) const;
    void executaFicheiro(const std::string& nomeFicheiro);
    bool grava(const std::string& nome);
    bool recupera(const std::string& nome);
    void encerra();
};

#endif
