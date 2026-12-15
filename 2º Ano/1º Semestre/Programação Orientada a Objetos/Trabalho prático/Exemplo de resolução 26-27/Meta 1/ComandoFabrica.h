#ifndef COMANDOFABRICA_H
#define COMANDOFABRICA_H

#include "Comando.h"

class ComandoFabrica : public Comando {
public:
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

#endif
