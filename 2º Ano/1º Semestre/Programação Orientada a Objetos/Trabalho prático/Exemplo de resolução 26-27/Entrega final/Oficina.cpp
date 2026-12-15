#include "Oficina.h"
#include "Fabrica.h"
#include "Item.h"
#include "KitHabitat.h"
#include "Settings.h"

Oficina::Oficina(char novaDirecao, int novaLinha, int novaColuna)
    : Maquina(novaDirecao, novaLinha, novaColuna),
      placasFerro(0), silicioPuro(0), agua(0),
      aProduzir(false), aProduzirNoInicio(false), progresso(0), melhorias(0) {
}

Maquina* Oficina::duplica() const { return new Oficina(*this); }
std::string Oficina::getNome() const { return "Oficina"; }
char Oficina::getSimbolo() const { return 'O'; }
int Oficina::getCusto() const { return Settings::oficina_custo; }

bool Oficina::receitaCompleta() const {
    return placasFerro == Settings::oficina_receita_placas_ferro &&
           silicioPuro == Settings::oficina_receita_silicio_puro &&
           agua == Settings::oficina_receita_agua;
}

int Oficina::getDuracaoBase() const {
    return Settings::oficina_duracao - melhorias * Settings::oficina_melhoria_reducao_duracao;
}

// Reconhece os ingredientes comparando-os com a receita (pelo caracter do item):
// p = placa de ferro, i = silicio puro, a = agua. So aceita o que ainda falta.
bool Oficina::recebeItem(Item* novoItem) {
    if (item != nullptr || aProduzir) return false;

    char simbolo = novoItem->getSimbolo();
    if (simbolo == 'p' && placasFerro < Settings::oficina_receita_placas_ferro) {
        placasFerro++;
    } else if (simbolo == 'i' && silicioPuro < Settings::oficina_receita_silicio_puro) {
        silicioPuro++;
    } else if (simbolo == 'a' && agua < Settings::oficina_receita_agua) {
        agua++;
    } else {
        return false;
    }

    // O ingrediente fica contado na receita, por isso o objeto ja nao e preciso.
    delete novoItem;

    // Com todos os ingredientes, a producao comeca.
    if (receitaCompleta()) {
        aProduzir = true;
        progresso = 0;
    }
    return true;
}

void Oficina::preparaInstante() {
    Maquina::preparaInstante();
    aProduzirNoInicio = aProduzir;
}

void Oficina::atua(Fabrica& fabrica) {
    // Tem um kit por entregar: enquanto nao o entregar nao aceita nada novo.
    if (item != nullptr) {
        if (entregaNaSaida(item, fabrica)) item = nullptr;
        return;
    }

    // A contagem so comeca no instante seguinte ao da chegada do ultimo ingrediente.
    if (!aProduzir || !aProduzirNoInicio) return;

    progresso++;
    if (progresso >= calculaDuracao(getDuracaoBase(), fabrica)) {
        item = new KitHabitat();
        placasFerro = 0;
        silicioPuro = 0;
        agua = 0;
        aProduzir = false;
        progresso = 0;
        fabrica.registaEvento(getIdentificacao() + " produziu k");
    }
}

// A melhoria de velocidade so pode ser feita o numero de vezes indicado em Settings.
int Oficina::getCustoMelhoria() const {
    if (melhorias >= Settings::oficina_melhoria_max) return 0;
    return Settings::oficina_melhoria_custo;
}

void Oficina::melhora() {
    melhorias++;
}

std::string Oficina::getConteudo() const {
    std::string texto = "placas " + std::to_string(placasFerro) + "/" +
                        std::to_string(Settings::oficina_receita_placas_ferro);
    texto += ", silicio puro " + std::to_string(silicioPuro) + "/" +
             std::to_string(Settings::oficina_receita_silicio_puro);
    texto += ", agua " + std::to_string(agua) + "/" + std::to_string(Settings::oficina_receita_agua);
    if (item != nullptr) texto += ", kit por entregar";
    return texto;
}

std::string Oficina::getDetalhes(const Fabrica& fabrica) const {
    std::string texto = "Melhorias de velocidade: " + std::to_string(melhorias) + " de " +
                        std::to_string(Settings::oficina_melhoria_max);
    if (aProduzir) {
        texto += "\nA produzir: " + std::to_string(progresso) + " de " +
                 std::to_string(calculaDuracao(getDuracaoBase(), fabrica)) + " instantes";
    } else {
        texto += "\nSem producao em curso";
    }
    return texto;
}
