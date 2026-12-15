#include "ComandoCarrega.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoCarrega::getNome() const { return "carrega"; }
std::string ComandoCarrega::getSintaxe() const { return "carrega <nome-do-ficheiro>"; }
bool ComandoCarrega::precisaFabrica() const { return false; }

void ComandoCarrega::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }
    if (simulador.temFabrica()) {
        std::cout << "A fabrica ja foi criada.\n";
        return;
    }

    std::string erro;
    if (!simulador.getFabrica().carregaMapa(parametros[0], erro)) {
        std::cout << "Mapa nao carregado: " << erro << "\n";
        return;
    }
    simulador.atualizaEcra();
}

std::string ComandoCarrega::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome-do-ficheiro> ficheiro de texto com o mapa (primeira linha: linhas e colunas; depois as linhas do mapa com os simbolos . # % $ ~).",
        "cria a fabrica a partir do mapa do ficheiro; cada deposito recebe uma quantidade aleatoria de materia-prima.",
        "faltam parametros, o ficheiro nao existe ou nao respeita o formato, ou a fabrica ja foi criada. Se falhar, a fabrica nao e criada.",
        "carrega mapa1.txt");
}
