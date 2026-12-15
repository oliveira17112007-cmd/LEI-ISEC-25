#ifndef COMANDO_H
#define COMANDO_H

#include <string>
#include <vector>

class Simulador;

// Classe base abstrata dos comandos do utilizador. Cada comando concreto
// valida os seus parametros, executa-se e gera a sua propria ajuda.
class Comando {
protected:
    // Funcoes de validacao usadas por varios comandos.
    static bool lerInteiro(const std::string& texto, int& valor);
    static bool lerPosicao(const std::string& texto, int& linha, int& coluna);
    static bool lerDirecao(const std::string& texto, char& direcao);

    // Monta o texto de ajuda detalhada, com a mesma estrutura em todos os comandos.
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
    virtual void executa(Simulador& simulador, const std::vector<std::string>& parametros) = 0;
};

#endif
