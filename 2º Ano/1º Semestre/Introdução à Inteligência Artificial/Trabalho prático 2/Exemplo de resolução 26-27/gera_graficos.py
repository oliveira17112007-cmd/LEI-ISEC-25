"""Gera os gráficos do relatório a partir de resultados_resumo.csv.

Cada gráfico fica em Graficos\\<nome>.png.
Uso:  py gera_graficos.py
Requer: matplotlib  (py -m pip install matplotlib)
"""
import csv
import math
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

OTIMOS = {"projets_10.txt": 530, "projets_30.txt": 429,
          "projets_70.txt": 805, "projets_150.txt": 2442}
ROTULOS = {"projets_10.txt": "10 projetos", "projets_30.txt": "30 projetos",
           "projets_70.txt": "70 projetos", "projets_150.txt": "150 projetos"}
INSTANCIAS = list(OTIMOS)
PASTA = "Graficos"

dados = {}
with open("resultados_resumo.csv", newline="", encoding="utf-8") as f:
    for r in csv.DictReader(f):
        dados[(r["configuracao"], r["instancia"])] = r

def pct_otimo(cfg, inst):
    """(média em % do ótimo, desvio-padrão em % do ótimo); NaN se não houve válidas"""
    r = dados.get((cfg, inst))
    if r is None:
        raise KeyError(f"Configuração não encontrada: {cfg} / {inst}")
    if not r["media_valida"]:
        return math.nan, 0.0
    o = OTIMOS[inst]
    return 100 * float(r["media_valida"]) / o, 100 * float(r["desvio_padrao"]) / o

def guarda(fig, nome):
    os.makedirs(PASTA, exist_ok=True)
    fig.tight_layout()
    fig.savefig(os.path.join(PASTA, nome + ".png"), dpi=150)
    plt.close(fig)
    print("criado", os.path.join(PASTA, nome + ".png"))

def grafico_pontos(configs, titulo, nome):
    """Benefício médio em % do ótimo, por instância, com barra de desvio-padrão.
    Usa pontos e não barras para não começar o eixo em zero, onde as
    diferenças ficariam invisíveis."""
    fig, ax = plt.subplots(figsize=(9, 5.5))
    n = len(configs)
    for k, cfg in enumerate(configs):
        ys, es = zip(*(pct_otimo(cfg, i) for i in INSTANCIAS))
        desloca = (k - (n - 1) / 2) * 0.06
        xs = [i + desloca for i in range(len(INSTANCIAS))]
        ax.errorbar(xs, ys, yerr=es, marker="o", capsize=4, label=cfg)
    ax.set_xticks(range(len(INSTANCIAS)))
    ax.set_xticklabels([ROTULOS[i] for i in INSTANCIAS])
    ax.set_ylabel("Benefício médio (% do ótimo)")
    ax.set_title(titulo)
    ax.grid(alpha=0.3)
    ax.legend(fontsize=8)
    guarda(fig, nome)

def grafico_barras(configs, campo, titulo, ylabel, nome, transforma=lambda v: v):
    """Barras agrupadas: um grupo por instância, uma barra por configuração."""
    fig, ax = plt.subplots(figsize=(10, 5.5))
    n = len(configs)
    largura = 0.8 / n
    for k, cfg in enumerate(configs):
        valores = [transforma(float(dados[(cfg, i)][campo])) for i in INSTANCIAS]
        xs = [i - 0.4 + largura * (k + 0.5) for i in range(len(INSTANCIAS))]
        barras = ax.bar(xs, valores, width=largura, label=cfg)
        for b, v in zip(barras, valores):
            ax.annotate(f"{v:.1f}", (b.get_x() + b.get_width() / 2, v),
                        ha="center", va="bottom", fontsize=6)
    ax.set_xticks(range(len(INSTANCIAS)))
    ax.set_xticklabels([ROTULOS[i] for i in INSTANCIAS])
    ax.set_ylabel(ylabel)
    ax.set_title(titulo)
    ax.grid(axis="y", alpha=0.3)
    ax.legend(fontsize=8)
    guarda(fig, nome)

def main():
    os.makedirs(PASTA, exist_ok=True)

    grafico_pontos(["TC iter=1000", "TC iter=10000", "TC iter=50000"],
                   "Trepa-Colinas: efeito do número de iterações", "01_TC_iteracoes")
    grafico_pontos(["RS iter=1000", "RS iter=10000", "RS iter=50000"],
                   "Recristalização Simulada: efeito do número de iterações", "02_RS_iteracoes")
    grafico_pontos(["TC aceita_iguais=0", "TC aceita_iguais=1",
                    "RS aceita_iguais=0", "RS aceita_iguais=1"],
                   "Critério de aceitação de soluções com qualidade igual", "03_aceitacao_iguais")
    grafico_pontos(["TC viz=inverte", "TC viz=troca", "RS viz=inverte", "RS viz=troca"],
                   "Comparação das duas vizinhanças", "04_vizinhancas")
    grafico_pontos(["RS tmax=10", "RS tmax=100", "RS tmax=1000"],
                   "Recristalização Simulada: temperatura inicial (tmax)", "05_RS_tmax")
    grafico_pontos(["RS tmin=0.01", "RS tmin=1", "RS tmin=10"],
                   "Recristalização Simulada: temperatura final (tmin)", "06_RS_tmin")
    grafico_pontos(["RS alfa=0.99", "RS alfa=0.999", "RS alfa=0.9999"],
                   "Recristalização Simulada: fator de arrefecimento (alfa)", "07_RS_alfa")

    grafico_pontos(["AG pop=20", "AG pop=50", "AG pop=100", "AG pop=200"],
                   "Algoritmo genético: tamanho da população", "08_AG_populacao")
    grafico_pontos(["AG pr=0.5", "AG pr=0.7", "AG pr=0.9"],
                   "Algoritmo genético: probabilidade de recombinação", "09_AG_recombinacao_prob")
    grafico_pontos(["AG pm=0.001", "AG pm=0.01", "AG pm=0.05"],
                   "Algoritmo genético: probabilidade de mutação", "10_AG_mutacao_prob")
    grafico_pontos(["AG sel=torneio", "AG sel=roleta"],
                   "Algoritmo genético: método de seleção", "11_AG_selecao")
    grafico_pontos(["AG rec=um_ponto", "AG rec=uniforme"],
                   "Algoritmo genético: operador de recombinação", "12_AG_recombinacao")
    grafico_pontos(["AG mut=inverte", "AG mut=troca"],
                   "Algoritmo genético: operador de mutação", "13_AG_mutacao")

    restricoes = ["TC penalizacao", "TC reparacao", "RS penalizacao",
                  "RS reparacao", "AG penalizacao", "AG reparacao"]
    grafico_barras(restricoes, "pct_geradas_invalidas",
                   "Percentagem de soluções geradas inválidas (antes de reparar/penalizar)",
                   "% de soluções geradas inválidas", "14_invalidas_geradas")
    grafico_barras(restricoes, "pct_finais_invalidas",
                   "Percentagem de execuções cuja solução final é inválida",
                   "% de execuções com solução final inválida", "15_invalidas_finais")
    grafico_pontos(restricoes, "Penalização vs reparação (% do ótimo)", "16_penalizacao_vs_reparacao")

    finais = ["Melhor PL", "Melhor AG", "Hibrido1 TC pop inicial", "Hibrido2 RS no melhor"]
    grafico_pontos(finais, "Comparação final dos métodos (% do ótimo)", "17_comparacao_final")
    grafico_barras(finais, "media_avaliacoes",
                   "Custo computacional: avaliações por execução",
                   "Avaliações (média das 10 execuções)", "18_custo_avaliacoes")

if __name__ == "__main__":
    main()
