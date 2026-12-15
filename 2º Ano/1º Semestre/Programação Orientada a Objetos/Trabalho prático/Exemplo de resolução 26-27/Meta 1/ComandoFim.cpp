#include "ComandoFim.h"

#include "Simulador.h"

#include <iostream>
#include <sstream>
#include <string>

bool ComandoFim::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string extra;

    if (entrada >> extra) {
        std::cout << "O comando fim nao recebe parametros.\n";
        return false;
    }

    simulador.encerra();
    return true;
}
