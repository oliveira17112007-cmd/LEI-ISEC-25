#include <stdio.h>
#include <string.h>
#include <math.h>
#include "utils.h"
#include "funcao.h"
#include "pesquisa_local.h"
#include "genetico.h"

#define NUM_EXECUCOES 10

static const Config TC_BASE = {
    .algoritmo = TREPA_COLINAS, .restricao = REPARACAO,
    .vizinhanca = 1, .num_iter = 10000, .aceita_iguais = 1
};

static const Config RS_BASE = {
    .algoritmo = RECRISTALIZACAO, .restricao = REPARACAO,
    .vizinhanca = 1, .num_iter = 10000, .aceita_iguais = 1,
    .tmax = 100, .tmin = 0.01, .alfa = 0.999
};

static const Config AG_BASE = {
    .algoritmo = GENETICO, .restricao = REPARACAO,
    .tam_pop = 100, .num_ger = 300, .pr = 0.7, .pm = 0.01,
    .selecao = 1, .recombinacao = 1, .mutacao = 1
};

static const Config MELHOR_PL = {
    .algoritmo = RECRISTALIZACAO, .restricao = REPARACAO,
    .vizinhanca = 1, .num_iter = 10000, .aceita_iguais = 1,
    .tmax = 100, .tmin = 0.01, .alfa = 0.9999
};

static const Config MELHOR_AG = {
    .algoritmo = GENETICO, .restricao = REPARACAO,
    .tam_pop = 200, .num_ger = 300, .pr = 0.7, .pm = 0.01,
    .selecao = 1, .recombinacao = 1, .mutacao = 1
};

static FILE *f_exec, *f_resumo, *f_sol;
static Dados dados;
static char *instancia;

static void corre(char *estudo, Config c)
{
    int sol[MAX_N], melhor_sol[MAX_N];
    int validos[NUM_EXECUCOES];
    int num_validas = 0, melhor = 0;
    double soma_pct = 0, soma_aval = 0, media = 0, desvio = 0;

    for (int r = 1; r <= NUM_EXECUCOES; r++) {
        init_rand(r);
        num_avaliacoes = 0;
        num_invalidas = 0;

        if (c.algoritmo == TREPA_COLINAS || c.algoritmo == RECRISTALIZACAO) {
            gera_sol_inicial(sol, dados.n);
            if (c.algoritmo == TREPA_COLINAS)
                trepa_colinas(sol, &dados, &c);
            else
                recristalizacao(sol, &dados, &c);
        }
        else
            algoritmo_genetico(sol, &dados, &c);

        int beneficio = calcula_beneficio(sol, &dados);
        int conflitos = conta_conflitos(sol, &dados);
        double pct = 100.0 * num_invalidas / num_avaliacoes;

        fprintf(f_exec, "%s,%s,%s,%d,%d,%d,%d,%ld,%.2f\n", instancia, estudo, c.nome,
                r, beneficio, conflitos, conflitos == 0, num_avaliacoes, pct);

        soma_pct += pct;
        soma_aval += num_avaliacoes;
        if (conflitos == 0) {
            if (num_validas == 0 || beneficio > melhor) {
                melhor = beneficio;
                copia(melhor_sol, sol, dados.n);
            }
            validos[num_validas++] = beneficio;
        }
    }

    for (int i = 0; i < num_validas; i++)
        media += validos[i];
    if (num_validas > 0)
        media /= num_validas;
    for (int i = 0; i < num_validas; i++)
        desvio += (validos[i] - media) * (validos[i] - media);
    if (num_validas > 1)
        desvio = sqrt(desvio / (num_validas - 1));

    double pct_finais = 100.0 * (NUM_EXECUCOES - num_validas) / NUM_EXECUCOES;

    fprintf(f_resumo, "%s,%s,%s,", instancia, estudo, c.nome);
    if (num_validas > 0)
        fprintf(f_resumo, "%d,%.2f,%.2f,", melhor, media, desvio);
    else
        fprintf(f_resumo, ",,,");
    fprintf(f_resumo, "%.1f,%.2f,%.0f\n", pct_finais, soma_pct / NUM_EXECUCOES,
            soma_aval / NUM_EXECUCOES);

    printf("  %-28s", c.nome);
    if (num_validas > 0) {
        printf(" melhor=%6d  media=%9.1f  dp=%7.1f  finais_invalidas=%5.1f%%\n",
               melhor, media, desvio, pct_finais);
        fprintf(f_sol, "%s | %s | %s | beneficio %d | projetos: ",
                instancia, estudo, c.nome, melhor);
        escreve_solucao(f_sol, melhor_sol, dados.n);
    }
    else
        printf(" sem solucoes validas\n");
}

static void plano_experiencias(void)
{
    Config c;
    Config pl[2] = { TC_BASE, RS_BASE };
    char *sigla[2] = { "TC", "RS" };
    char *nome_restricao[] = { "", "penalizacao", "reparacao" };
    char *nome_vizinhanca[] = { "", "inverte", "troca" };

    int iteracoes[] = { 1000, 10000, 50000 };

    for (int a = 0; a < 2; a++) {
        printf(" [%s]\n", sigla[a]);
        for (int i = 0; i < 3; i++) {
            c = pl[a];
            c.num_iter = iteracoes[i];
            sprintf(c.nome, "%s iter=%d", sigla[a], c.num_iter);
            corre("PL iteracoes", c);
        }
        for (int v = 0; v <= 1; v++) {
            c = pl[a];
            c.aceita_iguais = v;
            sprintf(c.nome, "%s aceita_iguais=%d", sigla[a], v);
            corre("PL aceita iguais", c);
        }
        for (int v = 1; v <= 2; v++) {
            c = pl[a];
            c.vizinhanca = v;
            sprintf(c.nome, "%s viz=%s", sigla[a], nome_vizinhanca[v]);
            corre("PL vizinhanca", c);
        }
        for (int r = PENALIZACAO; r <= REPARACAO; r++) {
            c = pl[a];
            c.restricao = r;
            sprintf(c.nome, "%s %s", sigla[a], nome_restricao[r]);
            corre("PL restricao", c);
        }
    }

    double tmax[] = { 10, 100, 1000 };
    double tmin[] = { 0.01, 1, 10 };
    double alfa[] = { 0.99, 0.999, 0.9999 };

    printf(" [RS temperaturas]\n");
    for (int i = 0; i < 3; i++) {
        c = RS_BASE;
        c.tmax = tmax[i];
        sprintf(c.nome, "RS tmax=%g", c.tmax);
        corre("RS tmax", c);
    }
    for (int i = 0; i < 3; i++) {
        c = RS_BASE;
        c.tmin = tmin[i];
        sprintf(c.nome, "RS tmin=%g", c.tmin);
        corre("RS tmin", c);
    }
    for (int i = 0; i < 3; i++) {
        c = RS_BASE;
        c.alfa = alfa[i];
        sprintf(c.nome, "RS alfa=%g", c.alfa);
        corre("RS alfa", c);
    }

    int pops[] = { 20, 50, 100, 200 };
    double prs[] = { 0.5, 0.7, 0.9 };
    double pms[] = { 0.001, 0.01, 0.05 };
    char *nome_selecao[] = { "", "torneio", "roleta" };
    char *nome_recombinacao[] = { "", "um_ponto", "uniforme" };
    char *nome_mutacao[] = { "", "inverte", "troca" };

    printf(" [AG]\n");
    for (int i = 0; i < 4; i++) {
        c = AG_BASE;
        c.tam_pop = pops[i];
        sprintf(c.nome, "AG pop=%d", c.tam_pop);
        corre("AG populacao", c);
    }
    for (int i = 0; i < 3; i++) {
        c = AG_BASE;
        c.pr = prs[i];
        sprintf(c.nome, "AG pr=%g", c.pr);
        corre("AG prob recombinacao", c);
    }
    for (int i = 0; i < 3; i++) {
        c = AG_BASE;
        c.pm = pms[i];
        sprintf(c.nome, "AG pm=%g", c.pm);
        corre("AG prob mutacao", c);
    }
    for (int v = 1; v <= 2; v++) {
        c = AG_BASE;
        c.selecao = v;
        sprintf(c.nome, "AG sel=%s", nome_selecao[v]);
        corre("AG selecao", c);
    }
    for (int v = 1; v <= 2; v++) {
        c = AG_BASE;
        c.recombinacao = v;
        sprintf(c.nome, "AG rec=%s", nome_recombinacao[v]);
        corre("AG recombinacao", c);
    }
    for (int v = 1; v <= 2; v++) {
        c = AG_BASE;
        c.mutacao = v;
        sprintf(c.nome, "AG mut=%s", nome_mutacao[v]);
        corre("AG mutacao", c);
    }
    for (int r = PENALIZACAO; r <= REPARACAO; r++) {
        c = AG_BASE;
        c.restricao = r;
        sprintf(c.nome, "AG %s", nome_restricao[r]);
        corre("AG restricao", c);
    }

    printf(" [Final]\n");
    c = MELHOR_PL;
    strcpy(c.nome, "Melhor PL");
    corre("Final", c);

    c = MELHOR_AG;
    strcpy(c.nome, "Melhor AG");
    corre("Final", c);

    c = MELHOR_AG;
    c.algoritmo = HIBRIDO1;
    c.pl_hibrido = TREPA_COLINAS;
    c.vizinhanca = 1;
    c.aceita_iguais = 1;
    c.num_iter = 500;
    strcpy(c.nome, "Hibrido1 TC pop inicial");
    corre("Final", c);

    c = MELHOR_AG;
    c.algoritmo = HIBRIDO2;
    c.pl_hibrido = RECRISTALIZACAO;
    c.vizinhanca = MELHOR_PL.vizinhanca;
    c.aceita_iguais = MELHOR_PL.aceita_iguais;
    c.num_iter = MELHOR_PL.num_iter;
    c.tmax = MELHOR_PL.tmax;
    c.tmin = MELHOR_PL.tmin;
    c.alfa = MELHOR_PL.alfa;
    strcpy(c.nome, "Hibrido2 RS no melhor");
    corre("Final", c);
}

static char *nome_base(char *caminho)
{
    char *nome = caminho;

    for (char *p = caminho; *p != '\0'; p++)
        if (*p == '/' || *p == '\\')
            nome = p + 1;
    return nome;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Uso: %s instancia1.txt [instancia2.txt ...]\n", argv[0]);
        return 1;
    }

    f_exec = fopen("resultados_execucoes.csv", "w");
    f_resumo = fopen("resultados_resumo.csv", "w");
    f_sol = fopen("melhores_solucoes.txt", "w");
    if (f_exec == NULL || f_resumo == NULL || f_sol == NULL) {
        printf("Erro: nao foi possivel criar os ficheiros de resultados\n");
        return 1;
    }
    fprintf(f_exec, "instancia,estudo,configuracao,execucao,beneficio,conflitos,"
                    "valida,avaliacoes,pct_geradas_invalidas\n");
    fprintf(f_resumo, "instancia,estudo,configuracao,melhor_valido,media_valida,"
                      "desvio_padrao,pct_finais_invalidas,pct_geradas_invalidas,"
                      "media_avaliacoes\n");

    for (int i = 1; i < argc; i++) {
        if (!le_dados(argv[i], &dados))
            continue;
        instancia = nome_base(argv[i]);
        printf("\n===== %s (N=%d, M=%d) =====\n", instancia, dados.n, dados.m);
        plano_experiencias();
    }

    fclose(f_exec);
    fclose(f_resumo);
    fclose(f_sol);
    printf("\nResultados em resultados_execucoes.csv, resultados_resumo.csv "
           "e melhores_solucoes.txt\n");
    return 0;
}
