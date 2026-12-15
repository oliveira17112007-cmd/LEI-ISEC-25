#include "Comandos.h"
#include "Simulador.h"
#include "Settings.h"

#include <iostream>
#include <sstream>
#include <string>

// ---------------------------------------------------------------------
// Funcoes auxiliares de validacao (usadas por varios comandos)
// ---------------------------------------------------------------------

static bool coordenadaValida(const std::string& coordenada) {
    if (coordenada.size() != 2) return false;
    if (coordenada[0] < 'a' || coordenada[0] > 'z') return false;
    if (coordenada[1] < 'a' || coordenada[1] > 'z') return false;
    return true;
}

static bool direcaoValida(const std::string& direcao) {
    if (direcao.size() != 1) return false;
    return direcao[0] == 'c' || direcao[0] == 'b' ||
           direcao[0] == 'e' || direcao[0] == 'd';
}

static bool tipoMaquinaValido(const std::string& tipo) {
    if (tipo.size() != 1) return false;
    return tipo[0] == 'p' || tipo[0] == 't' || tipo[0] == 'r' ||
           tipo[0] == 'o' || tipo[0] == 's' || tipo[0] == 'l';
}

// Converte um texto num inteiro; so aceita se o texto for todo um inteiro.
static bool lerInteiro(const std::string& texto, int& valor) {
    std::istringstream entrada(texto);
    char resto;
    if (!(entrada >> valor)) return false;
    if (entrada >> resto) return false;
    return true;
}

static bool temMaisParametros(std::istringstream& entrada) {
    std::string extra;
    return static_cast<bool>(entrada >> extra);
}

// ---------------------------------------------------------------------
// fabrica
// ---------------------------------------------------------------------

std::string ComandoFabrica::getNome() const { return "fabrica"; }
std::string ComandoFabrica::getSintaxe() const { return "fabrica <nl> <nc>"; }
bool ComandoFabrica::precisaFabrica() const { return false; }

bool ComandoFabrica::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string textoLinhas;
    std::string textoColunas;
    int linhas = 0;
    int colunas = 0;
    if (!(entrada >> textoLinhas >> textoColunas) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!lerInteiro(textoLinhas, linhas) || !lerInteiro(textoColunas, colunas)) {
        std::cout << "O numero de linhas e de colunas tem de ser inteiro.\n";
        return false;
    }
    if (linhas < 1 || linhas > Settings::fabrica_max_linhas ||
        colunas < 1 || colunas > Settings::fabrica_max_colunas) {
        std::cout << "As dimensoes tem de estar entre 1 e " << Settings::fabrica_max_linhas << ".\n";
        return false;
    }
    if (simulador.temFabrica()) {
        std::cout << "A fabrica ja foi criada.\n";
        return false;
    }
    if (!simulador.criaFabrica(linhas, colunas)) {
        std::cout << "Nao foi possivel criar a fabrica.\n";
        return false;
    }
    return true;
}

std::string ComandoFabrica::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nl> numero de linhas e <nc> numero de colunas, inteiros entre 1 e " +
            std::to_string(Settings::fabrica_max_linhas) + ".",
        "cria a fabrica com as dimensoes indicadas e coloca crateras e depositos em posicoes aleatorias, nas quantidades definidas em Settings (se a fabrica for pequena, coloca apenas os que couberem).",
        "faltam parametros, os valores nao sao inteiros ou estao fora dos limites, ou a fabrica ja foi criada (por fabrica ou carrega).",
        "fabrica 12 20");
}

// ---------------------------------------------------------------------
// carrega
// ---------------------------------------------------------------------

std::string ComandoCarrega::getNome() const { return "carrega"; }
std::string ComandoCarrega::getSintaxe() const { return "carrega <nome-do-ficheiro>"; }
bool ComandoCarrega::precisaFabrica() const { return false; }

bool ComandoCarrega::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (!(entrada >> nome) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (simulador.temFabrica()) {
        std::cout << "A fabrica ja foi criada.\n";
        return false;
    }
    std::string erro;
    if (!simulador.carregaFabrica(nome, erro)) {
        std::cout << "Mapa nao carregado: " << erro << "\n";
        return false;
    }
    return true;
}

std::string ComandoCarrega::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome-do-ficheiro> nome do ficheiro de texto com o mapa (primeira linha: linhas e colunas; depois as linhas do mapa com os simbolos . # % $ ~).",
        "cria a fabrica a partir do mapa do ficheiro; cada deposito recebe uma quantidade aleatoria de materia-prima.",
        "faltam parametros, o ficheiro nao existe ou nao respeita o formato (dimensoes, comprimento das linhas, simbolos), ou a fabrica ja foi criada. Se falhar, a fabrica nao e criada.",
        "carrega mapa1.txt");
}

// ---------------------------------------------------------------------
// avanca
// ---------------------------------------------------------------------

std::string ComandoAvanca::getNome() const { return "avanca"; }
std::string ComandoAvanca::getSintaxe() const { return "avanca [n]"; }

bool ComandoAvanca::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string texto;
    int numero = 1;
    if (entrada >> texto) {
        if (temMaisParametros(entrada)) {
            std::cout << "Sintaxe: " << getSintaxe() << "\n";
            return false;
        }
        if (!lerInteiro(texto, numero)) {
            std::cout << "O numero de instantes tem de ser um inteiro.\n";
            return false;
        }
        if (numero <= 0) {
            std::cout << "O numero de instantes tem de ser positivo.\n";
            return false;
        }
    }
    return simulador.avanca(numero);
}

std::string ComandoAvanca::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "[n] numero de instantes a avancar, inteiro positivo (opcional; por omissao 1).",
        "avanca n instantes, um de cada vez; em cada instante as maquinas atuam e o ecra e apresentado.",
        "n nao e um inteiro, e zero ou negativo, ou foram escritos parametros a mais.",
        "avanca 10");
}

// ---------------------------------------------------------------------
// compra
// ---------------------------------------------------------------------

std::string ComandoCompra::getNome() const { return "compra"; }
std::string ComandoCompra::getSintaxe() const { return "compra <tipo> <lc> <dir>"; }

bool ComandoCompra::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string tipo;
    std::string coordenada;
    std::string direcao;
    if (!(entrada >> tipo >> coordenada >> direcao) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!tipoMaquinaValido(tipo)) {
        std::cout << "Tipo invalido: use p, t, r, o, s ou l.\n";
        return false;
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo ce.\n";
        return false;
    }
    if (!direcaoValida(direcao)) {
        std::cout << "Direcao invalida: use c, b, e ou d.\n";
        return false;
    }
    std::string erro;
    if (!simulador.compra(tipo[0], coordenada, direcao[0], erro)) {
        std::cout << "Compra impossivel: " << erro << "\n";
        return false;
    }
    return true;
}

std::string ComandoCompra::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<tipo> p perfuradora, t transportador, r refinaria, o oficina, s silo, l lancador; <lc> posicao (linha e coluna, duas letras); <dir> direcao de saida: c cima, b baixo, e esquerda, d direita.",
        "compra a maquina, coloca-a na posicao indicada com a direcao de saida dada e desconta o custo aos creditos.",
        "o tipo ou a direcao sao invalidos, a posicao esta fora da fabrica, ocupada ou e uma cratera, ou nao ha creditos suficientes.",
        "compra t ce d");
}

// ---------------------------------------------------------------------
// vende
// ---------------------------------------------------------------------

std::string ComandoVende::getNome() const { return "vende"; }
std::string ComandoVende::getSintaxe() const { return "vende <lc>"; }

bool ComandoVende::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string coordenada;
    if (!(entrada >> coordenada) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo ce.\n";
        return false;
    }
    std::string erro;
    if (!simulador.vende(coordenada, erro)) {
        std::cout << "Venda impossivel: " << erro << "\n";
        return false;
    }
    return true;
}

std::string ComandoVende::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina a vender (linha e coluna, duas letras).",
        "vende a maquina: a fabrica recebe 50% do custo de compra e os itens que estavam dentro da maquina perdem-se.",
        "a posicao e invalida, esta fora da fabrica ou nao tem nenhuma maquina.",
        "vende ce");
}

// ---------------------------------------------------------------------
// roda
// ---------------------------------------------------------------------

std::string ComandoRoda::getNome() const { return "roda"; }
std::string ComandoRoda::getSintaxe() const { return "roda <lc> <dir>"; }

bool ComandoRoda::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string coordenada;
    std::string direcao;
    if (!(entrada >> coordenada >> direcao) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo ce.\n";
        return false;
    }
    if (!direcaoValida(direcao)) {
        std::cout << "Direcao invalida: use c, b, e ou d.\n";
        return false;
    }
    std::string erro;
    if (!simulador.roda(coordenada, direcao[0], erro)) {
        std::cout << "Nao foi possivel rodar: " << erro << "\n";
        return false;
    }
    return true;
}

std::string ComandoRoda::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina (linha e coluna, duas letras); <dir> nova direcao de saida: c cima, b baixo, e esquerda, d direita.",
        "muda a direcao de saida da maquina que esta na posicao indicada.",
        "a posicao ou a direcao sao invalidas, a posicao esta fora da fabrica ou nao tem nenhuma maquina.",
        "roda ce b");
}

// ---------------------------------------------------------------------
// melhora (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoMelhora::getNome() const { return "melhora"; }
std::string ComandoMelhora::getSintaxe() const { return "melhora <lc>"; }

bool ComandoMelhora::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string coordenada;
    if (!(entrada >> coordenada) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo hi.\n";
        return false;
    }
    if (!simulador.coordenadaDentroFabrica(coordenada)) {
        std::cout << "A posicao esta fora dos limites da fabrica.\n";
        return false;
    }
    std::cout << "Comando melhora: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoMelhora::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao da maquina a melhorar (linha e coluna, duas letras).",
        "melhora a maquina conforme o seu tipo, pagando o respetivo custo (nesta versao so valida os parametros; a melhoria sera implementada na entrega final).",
        "faltam parametros, a posicao e invalida ou esta fora dos limites da fabrica.",
        "melhora hi");
}

// ---------------------------------------------------------------------
// contrata (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoContrata::getNome() const { return "contrata"; }
std::string ComandoContrata::getSintaxe() const { return "contrata <nome>"; }

bool ComandoContrata::executa(Simulador&, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (!(entrada >> nome) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    std::cout << "Comando contrata: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoContrata::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome do engenheiro, uma so palavra (pode repetir-se; o identificador e gerado automaticamente).",
        "contrata um engenheiro, que fica livre, pagando o custo de contratacao (nesta versao so valida os parametros; a contratacao sera implementada na entrega final).",
        "falta o nome ou foram escritas palavras a mais.",
        "contrata joaquim");
}

// ---------------------------------------------------------------------
// atribui (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoAtribui::getNome() const { return "atribui"; }
std::string ComandoAtribui::getSintaxe() const { return "atribui <id> <lc>"; }

bool ComandoAtribui::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string textoId;
    std::string coordenada;
    int id = 0;
    if (!(entrada >> textoId >> coordenada) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!lerInteiro(textoId, id) || id <= 0) {
        std::cout << "O identificador do engenheiro tem de ser um inteiro positivo.\n";
        return false;
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo hr.\n";
        return false;
    }
    if (!simulador.coordenadaDentroFabrica(coordenada)) {
        std::cout << "A posicao esta fora dos limites da fabrica.\n";
        return false;
    }
    std::cout << "Comando atribui: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoAtribui::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<id> numero do engenheiro (inteiro positivo); <lc> posicao da maquina (linha e coluna, duas letras).",
        "atribui o engenheiro a maquina da posicao indicada (nesta versao so valida os parametros; a atribuicao sera implementada na entrega final).",
        "o id nao e um inteiro positivo, a posicao e invalida ou esta fora dos limites da fabrica.",
        "atribui 2 hr");
}

// ---------------------------------------------------------------------
// despede (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoDespede::getNome() const { return "despede"; }
std::string ComandoDespede::getSintaxe() const { return "despede <id>"; }

bool ComandoDespede::executa(Simulador&, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string textoId;
    int id = 0;
    if (!(entrada >> textoId) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (!lerInteiro(textoId, id) || id <= 0) {
        std::cout << "O identificador do engenheiro tem de ser um inteiro positivo.\n";
        return false;
    }
    std::cout << "Comando despede: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoDespede::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<id> numero do engenheiro (inteiro positivo).",
        "envia o engenheiro para a Terra: deixa de fazer parte da fabrica e de receber salario (nesta versao so valida os parametros; sera implementado na entrega final).",
        "o id nao e um inteiro positivo ou foram escritos parametros a mais.",
        "despede 2");
}

// ---------------------------------------------------------------------
// estado
// ---------------------------------------------------------------------

std::string ComandoEstado::getNome() const { return "estado"; }
std::string ComandoEstado::getSintaxe() const { return "estado"; }

bool ComandoEstado::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    if (temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    simulador.mostraEstado();
    return true;
}

std::string ComandoEstado::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "nao tem parametros.",
        "mostra o instante, os creditos, as maquinas (tipo, posicao, direcao, engenheiros associados e conteudo), os engenheiros e o total de itens enviados para a Terra, de cada tipo.",
        "foram escritos parametros.",
        "estado");
}

// ---------------------------------------------------------------------
// lposicao
// ---------------------------------------------------------------------

std::string ComandoLPosicao::getNome() const { return "lposicao"; }
std::string ComandoLPosicao::getSintaxe() const { return "lposicao <lc> [n]"; }

bool ComandoLPosicao::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string coordenada;
    std::string textoRaio;
    int raio = 0;
    if (!(entrada >> coordenada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    if (entrada >> textoRaio) {
        if (temMaisParametros(entrada)) {
            std::cout << "Sintaxe: " << getSintaxe() << "\n";
            return false;
        }
        if (!lerInteiro(textoRaio, raio) || raio < 0) {
            std::cout << "O raio tem de ser um inteiro nao negativo.\n";
            return false;
        }
    }
    if (!coordenadaValida(coordenada)) {
        std::cout << "Posicao invalida: use duas letras minusculas (linha e coluna), por exemplo df.\n";
        return false;
    }
    return simulador.mostraPosicao(coordenada[0] - 'a', coordenada[1] - 'a', raio);
}

std::string ComandoLPosicao::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<lc> posicao (linha e coluna, duas letras); [n] raio, inteiro nao negativo (opcional).",
        "mostra o terreno (e a quantidade de materia-prima, se for deposito) e a informacao da maquina da posicao. Com n, mostra todas as posicoes dentro do quadrado de raio n centrado em lc.",
        "a posicao e invalida ou esta fora da fabrica, n nao e um inteiro nao negativo, ou foram escritos parametros a mais.",
        "lposicao df 2");
}

// ---------------------------------------------------------------------
// grava (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoGrava::getNome() const { return "grava"; }
std::string ComandoGrava::getSintaxe() const { return "grava <nome>"; }

bool ComandoGrava::executa(Simulador&, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (!(entrada >> nome) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    std::cout << "Comando grava: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoGrava::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome a associar a copia (uma so palavra).",
        "guarda em memoria uma copia da fabrica com o nome indicado, substituindo uma copia anterior com o mesmo nome (nesta versao so valida os parametros; sera implementado na entrega final).",
        "falta o nome ou foram escritas palavras a mais.",
        "grava antes");
}

// ---------------------------------------------------------------------
// recupera (neste checkpoint apenas valida os parametros)
// ---------------------------------------------------------------------

std::string ComandoRecupera::getNome() const { return "recupera"; }
std::string ComandoRecupera::getSintaxe() const { return "recupera <nome>"; }

bool ComandoRecupera::executa(Simulador&, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (!(entrada >> nome) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    std::cout << "Comando recupera: funcionalidade ainda nao implementada neste checkpoint.\n";
    return true;
}

std::string ComandoRecupera::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome> nome da copia a recuperar (uma so palavra).",
        "repoe a fabrica como estava quando a copia foi gravada; os engenheiros ficam livres (nesta versao so valida os parametros; sera implementado na entrega final).",
        "falta o nome ou foram escritas palavras a mais.",
        "recupera antes");
}

// ---------------------------------------------------------------------
// executa
// ---------------------------------------------------------------------

std::string ComandoExecuta::getNome() const { return "executa"; }
std::string ComandoExecuta::getSintaxe() const { return "executa <nome-do-ficheiro>"; }
bool ComandoExecuta::precisaFabrica() const { return false; }

bool ComandoExecuta::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (!(entrada >> nome) || temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    return simulador.executaFicheiro(nome);
}

std::string ComandoExecuta::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "<nome-do-ficheiro> ficheiro de texto com um comando por linha.",
        "le e executa os comandos do ficheiro, com o mesmo processamento dos comandos escritos no teclado.",
        "faltam parametros, o ficheiro nao pode ser aberto, ou se excede o numero maximo de ficheiros executados uns dentro dos outros.",
        "executa teste1.txt");
}

// ---------------------------------------------------------------------
// ajuda
// ---------------------------------------------------------------------

std::string ComandoAjuda::getNome() const { return "ajuda"; }
std::string ComandoAjuda::getSintaxe() const { return "ajuda [comando]"; }
bool ComandoAjuda::precisaFabrica() const { return false; }

bool ComandoAjuda::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    std::string nome;
    if (entrada >> nome) {
        if (temMaisParametros(entrada)) {
            std::cout << "Sintaxe: " << getSintaxe() << "\n";
            return false;
        }
    }
    return simulador.mostraAjuda(nome);
}

std::string ComandoAjuda::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "[comando] nome de um comando (opcional).",
        "sem parametro, lista todos os comandos com a sintaxe resumida; com o nome de um comando, mostra a sua ajuda detalhada.",
        "o comando indicado nao existe ou foram escritos parametros a mais.",
        "ajuda compra");
}

// ---------------------------------------------------------------------
// fim
// ---------------------------------------------------------------------

std::string ComandoFim::getNome() const { return "fim"; }
std::string ComandoFim::getSintaxe() const { return "fim"; }
bool ComandoFim::precisaFabrica() const { return false; }

bool ComandoFim::executa(Simulador& simulador, const std::string& parametros) {
    std::istringstream entrada(parametros);
    if (temMaisParametros(entrada)) {
        std::cout << "Sintaxe: " << getSintaxe() << "\n";
        return false;
    }
    simulador.encerra();
    return true;
}

std::string ComandoFim::getAjuda() const {
    return formataAjuda(getSintaxe(),
        "nao tem parametros.",
        "encerra o programa, libertando todos os recursos utilizados.",
        "foram escritos parametros.",
        "fim");
}
