#include "ComandoEstado.h"
#include "Simulador.h"

#include <iostream>

std::string ComandoEstado::getNome() const { return "estado"; }
std::string ComandoEstado::getSintaxe() const { return "estado"; }

void ComandoEstado::executa(Simulador& simulador, const std::vector<std::string>& parametros) {
    if (!parametros.empty()) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return;
    }
    simulador.getFabrica().mostraEstado();
}

std::string ComandoEstado::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "nao tem parametros.",
        "mostra o instante, os creditos, as maquinas (tipo, posicao, direcao, engenheiros associados e conteudo), os engenheiros (numero, nome, livre ou maquina associada) e o total de itens enviados para a Terra, de cada tipo.",
        "foram escritos parametros.",
        "estado");
}
