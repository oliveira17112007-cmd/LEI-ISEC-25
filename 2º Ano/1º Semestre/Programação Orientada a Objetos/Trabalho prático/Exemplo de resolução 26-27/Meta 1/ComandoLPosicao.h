#ifndef COMANDOLPOSICAO_H
#define COMANDOLPOSICAO_H

#include "Comando.h"

class ComandoLPosicao : public Comando {
public:
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

#endif
