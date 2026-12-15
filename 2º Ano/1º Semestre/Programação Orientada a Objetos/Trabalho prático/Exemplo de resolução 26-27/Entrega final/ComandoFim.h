#ifndef COMANDOFIM_H
#define COMANDOFIM_H

#include "Comando.h"

class ComandoFim : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    void executa(Simulador& simulador, const std::vector<std::string>& parametros) override;
};

#endif
