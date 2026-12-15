#ifndef COMANDOS_H
#define COMANDOS_H

#include "Comando.h"

class ComandoFabrica : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoCarrega : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoAvanca : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoCompra : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoVende : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoRoda : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoMelhora : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoContrata : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoAtribui : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoDespede : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoEstado : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoLPosicao : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoGrava : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoRecupera : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoExecuta : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoAjuda : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

class ComandoFim : public Comando {
public:
    std::string getNome() const override;
    std::string getSintaxe() const override;
    std::string getAjuda() const override;
    bool precisaFabrica() const override;
    bool executa(Simulador& simulador, const std::string& parametros) override;
};

#endif
