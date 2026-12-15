#ifndef COMANDORECUPERA_H
#define COMANDORECUPERA_H

#include "Comando.h"

class ComandoRecupera : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    void executa(Simulador& simulador, const std::vector<std::string>& parametros) override;
};

#endif
