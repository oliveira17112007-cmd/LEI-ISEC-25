#include "ComandoExecuta.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoExecuta::getNome() const { return "executa"; }
std::string ComandoExecuta::getSintaxe() const { return "executa <nome-do-ficheiro>"; }
bool ComandoExecuta::precisaFabrica() const { return false; }

void ComandoExecuta::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (parametros.size() != 1) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }
    simulador.executaFicheiro(parametros[0]);
}

std::string ComandoExecuta::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome-do-ficheiro> ficheiro de texto com um comando por linha.",
        "le e executa os comandos do ficheiro, com o mesmo processamento dos comandos escritos no teclado.",
        "faltam parametros, o ficheiro nao pode ser aberto, ou foi excedido o numero maximo de ficheiros executados uns dentro dos outros.",
        "executa teste1.txt");
}
