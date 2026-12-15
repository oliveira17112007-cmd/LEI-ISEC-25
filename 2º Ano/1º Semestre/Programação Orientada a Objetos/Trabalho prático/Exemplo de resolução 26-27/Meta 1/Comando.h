#ifndef COMANDO_H
#define COMANDO_H

#include <string>

class Simulador;

class Comando {
public:
    virtual ~Comando() = default;
    virtual bool executa(Simulador& simulador, const std::string& parametros) = 0;
};

#endif
