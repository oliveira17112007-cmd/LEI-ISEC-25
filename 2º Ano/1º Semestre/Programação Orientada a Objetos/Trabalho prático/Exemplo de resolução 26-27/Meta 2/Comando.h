#ifndef COMANDO_H
#define COMANDO_H

#include <string>

class Simulador;

// Classe base abstrata dos comandos do utilizador. Cada comando concreto
// valida os seus parametros, executa-se e gera a sua propria ajuda.
class Comando {
protected:
    // Monta o texto de ajuda detalhada com a estrutura comum a todos os comandos.
    static std::string formataAjuda(const std::string& sintaxe,
                                    const std::string& parametros,
                                    const std::string& efeito,
                                    const std::string& falha,
                                    const std::string& exemplo);

public:
    virtual ~Comando();

    virtual std::string getNome() const = 0;
    virtual std::string getSintaxe() const = 0;
    virtual std::string getAjuda() const = 0;
    virtual bool precisaFabrica() const;
    virtual bool executa(Simulador& simulador, const std::string& parametros) = 0;
};

#endif
