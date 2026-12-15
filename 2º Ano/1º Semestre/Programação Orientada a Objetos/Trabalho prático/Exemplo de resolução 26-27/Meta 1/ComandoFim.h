#ifndef COMANDOFIM_H
#define COMANDOFIM_H

#include "Comando.h"

class ComandoFim : public Comando {
public:
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

#endif
