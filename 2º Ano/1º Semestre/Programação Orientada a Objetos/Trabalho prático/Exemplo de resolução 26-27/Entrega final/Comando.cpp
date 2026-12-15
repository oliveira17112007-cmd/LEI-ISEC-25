#include "Comando.h"

#include <sstream>

Comando::~Comando() {
}

// Por omissao, um comando so pode ser executado depois de a fabrica existir.
bool Comando::precisaFabrica() const {
    return true;
}

// So aceita se o texto for todo um numero inteiro (por exemplo "12", mas nao "12a").
bool Comando::lerInteiro(const std::string& texto, int& valor) {
    std::istringstream entrada(texto);
    char resto;
    if (!(entrada >> valor)) return false;
    if (entrada >> resto) return false;
    return true;
}

// Posicao com duas letras minusculas: a primeira e a linha, a segunda a coluna.
bool Comando::lerPosicao(const std::string& texto, int& linha, int& coluna) {
    if (texto.size() != 2) return false;
    if (texto[0] < 'a' || texto[0] > 'z') return false;
    if (texto[1] < 'a' || texto[1] > 'z') return false;
    linha = texto[0] - 'a';
    coluna = texto[1] - 'a';
    return true;
}

// Direcao: c (cima), b (baixo), e (esquerda) ou d (direita).
bool Comando::lerDirecao(const std::string& texto, char& direcao) {
    if (texto != "c" && texto != "b" && texto != "e" && texto != "d") return false;
    direcao = texto[0];
    return true;
}

std::string Comando::formataAjuda(const std::string& sintaxe,
                                  const std::string& parametros,
                                  const std::string& efeito,
                                  const std::string& falha,
                                  const std::string& exemplo) {
    std::string texto = "Sintaxe: " + sintaxe;
    texto += "\nParametros: " + parametros;
    texto += "\nEfeito: " + efeito;
    texto += "\nFalha quando: " + falha;
    texto += "\nExemplo: " + exemplo;
    return texto;
}
