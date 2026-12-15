#include "Comando.h"

Comando::~Comando() {
}

bool Comando::precisaFabrica() const {
    return true;
}

std::string Comando::formataAjuda(const std::string& sintaxe,
                                  const std::string& parametros,
                                  const std::string& efeito,
                                  const std::string& falha,
                                  const std::string& exemplo) {
    std::string texto = "Sintaxe: " + sintaxe;
    texto += "\nParametros: " + parametros;
    texto += "\nEfeito: " + efeito;
    texto += "\nFalha quando: " + falha;
    texto += "\nExemplo: " + exemplo;
    return texto;
}
