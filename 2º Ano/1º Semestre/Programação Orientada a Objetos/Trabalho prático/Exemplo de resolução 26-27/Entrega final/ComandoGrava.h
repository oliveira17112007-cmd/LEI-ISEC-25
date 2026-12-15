#ifndef COMANDOGRAVA_H
#define COMANDOGRAVA_H

#include "Comando.h"

class ComandoGrava : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    void executa(Simulador& simulador, const std::vector<std::string>& parametros) override;
};

#endif
