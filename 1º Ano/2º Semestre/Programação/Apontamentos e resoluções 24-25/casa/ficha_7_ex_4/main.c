#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ola.h"

typedef struct {
    char nome[15];
    char ident[15];
    int capacidade_max;
    int capacidade_atual;
}aquario;
typedef struct {
    char especie[15];
    char identi_p [15];
    float peso;
    char ident_aquario[15];

}peixe;
aquario* adicionaAquario(aquario *tab, int *total) {
    aquario t, *aux;
    printf("Indique o nome do aquario: \n");
    scanf("%14s",t.nome);
    printf("Indique o identificador do aquario:\n");
    scanf("%14s",t.ident);
    printf("Indique a capacidade maxima do aquario:\n");
    scanf("%d",&t.capacidade_max);
    t.capacidade_atual = 0;
    aux = realloc(tab, sizeof(aquario)*(*total+1));
    if (aux != NULL) {
        tab = aux;
        tab[*total] = t;
        (*total)++;
    }
    return tab;
}
aquario* eliminaAquario (aquario *tab, int *total) {
    aquario t, *aux;
    int i;
    char identificacao[15];
    printf("Indique o n_identificacao do aquario:\n");
    scanf("%14s",identificacao);
    if (*total == 1) {
        if (tab[0].capacidade_atual > 0) {
            return tab;
        }
        free(tab);
        *total = 0;
        return NULL;
    }
    for (i = 0; i < *total && strcmp(identificacao,tab[i].ident) != 0; i++)
        ;
    if (i == *total) {
        printf("Aquario nao existe!\n");
        return tab;
    }
    if(tab[i].capacidade_atual == 0) {
        t = tab[i];
        tab[i] = tab[*total-1];
        aux = realloc(tab, sizeof(aquario)*(*total-1));
        if (aux != NULL) {
            tab = aux;
            (*total)--;
        }
    }
    return tab;
}
void mostraTodosAquarios (aquario *tab, int total) {
    int i;
    if (total == 0) {
        printf("Nao existe nenhum aquario\n");
        return;
    }
    for (i = 0; i < total; i++) {
        printf("Nome: %s \t"
               "Nident: %s \t\n"
               "Capacidade_max: %d \n"
               "Capacidade atual (n_peixes): %d \n", tab[i].nome,tab[i].ident,tab[i].capacidade_max,tab[i].capacidade_atual);
    }
}
void peixesNoAquario ( peixe *tabela, int total_peixe) {
    char nomeident[15];
    printf("Indique o nome de ident do aquario:\n");
    scanf("%14s",nomeident);
    if (total_peixe == 0) {
        printf("Nao existem peixes!\n");
        return;
    }
    for (int i = 0; i < total_peixe;i++) {
        if (strcmp(nomeident,tabela[i].ident_aquario) == 0) {
            printf("Peixe: %s \t Nident: %s",tabela[i].especie,tabela[i].identi_p);
        }
    }
}
peixe* adicionaPeixe (peixe *tabela, int *total_peixe, aquario *tab, int total_aquario ) {
    peixe *aux, t;
    int i;
    printf("Indique a especie:\n");
    scanf(" %14s",t.especie);
    printf("Indique o num de ident\n");
    scanf(" %14s",t.identi_p);
    printf("Indique o aquario onde quer adicionar o peixe\n");
    scanf(" %14s",t.ident_aquario);
    printf("Indique o peso do peixe\n");
    scanf("%f",&t.peso);
    while (getchar() != '\n');
    if (total_aquario == 0) {
        printf("Nao existem aquarios\n");
        return tabela;
    }
    for (i = 0; i < total_aquario && strcmp(t.ident_aquario,tab[i].ident)!=0;i++)
        ;
    if (i == total_aquario) {
        printf("Aquario nao encontrado");
        printf("Nao é possivel adicionar o peixe");
        return tabela;
    }
    if (tab[i].capacidade_atual >= tab[i].capacidade_max) {
        printf("Aquario cheio\n");
        return tabela;
    }
    aux = realloc(tabela,sizeof(peixe)*(*total_peixe+1));
    if (aux == NULL) {
        printf("Erro de alocacao de memoria\n");
        printf("Nao foi possivel adicionar o peixe\n");
        return tabela;
    }
    tabela = aux;
    tabela[*total_peixe] = t;
    (*total_peixe)++;
    tab[i].capacidade_atual++;
    return tabela;
}
peixe* eliminaPeixe (peixe *tabela, int *total_peixe, aquario *tab, int total_aquario) {
    peixe *aux,t;
    char identific [15];
    int i;
    printf("Indique o numero de ident do peixe a elimiar\n");
    scanf(" %14s",identific);
    if (*total_peixe == 0) {
        printf("Nao existem peixes\n");
        return tabela;
    }
    for (i = 0; i < *total_peixe && strcmp(identific,tabela[i].identi_p) != 0; i++)
        ;
    if (i == *total_peixe) {
        printf("Peixe nao encontrado\n");
        return tabela;
    }
    t = tabela[i];
    if (*total_peixe == 1) {
        free(tabela);
        *total_peixe = 0;
        return NULL;
    }
    tabela[i] = tabela[*total_peixe-1];
    aux = realloc(tabela,sizeof(peixe)*(*total_peixe-1));
    if (aux == NULL) {
        printf("Erro de alocacao de memoria\n");
        printf("Nao foi possivel eliminar o peixe\n");
        tabela[i] = t;
        return tabela;
    }
    tabela = aux;
    (*total_peixe)--;
    for (int j = 0; j < total_aquario; j++) {
        if (strcmp(t.ident_aquario,tab[j].ident) == 0) {
            tab[j].capacidade_atual--;
        }
    }
    return tabela;
}
void listaTodosPeixes (peixe *tabela, int total_peixe) {
    int i;
    if (total_peixe == 0) {
        printf("Nao existem peixes\n");
        return;
    }
    for (i = 0; i < total_peixe; i++) {
        printf("Peixe: %s \t N_ident: %s\t Ident_aquario: %s\n",tabela[i].especie,tabela[i].identi_p,tabela[i].ident_aquario);
    }
}
void transferePeixe (peixe *tabela, int total_peixe, aquario *tab,int total_aquario) {
    char ident[15],aquario_ident[15], aquario_anterior[15];
    int i,j,x;
    printf("Indique o n_ident do peixe a transferir\n");
    scanf(" %14s",ident);
    printf("Indique o aquario a transferir\n");
    scanf(" %14s",aquario_ident);
    if (total_peixe == 0) {
        printf("Nao existem peixes\n");
        return;
    }
    if (total_aquario == 0) {
        printf("Nao existem aquarios\n");
        return;
    }
    for (i = 0; i <total_peixe && strcmp(ident,tabela[i].identi_p) != 0;i++)
        ;
    if (i == total_peixe) {
        printf("Peixe nao encontrado\n");
        return;
    }
    strcpy(aquario_anterior,tabela[i].ident_aquario);
    for ( j = 0; j < total_aquario && strcmp(aquario_ident,tab[j].ident) != 0;j++)
        ;
    if (j == total_aquario) {
        printf("Aquario nao encontrado\n");
        return;
    }
    if (tab[j].capacidade_atual >= tab[j].capacidade_max) {
        printf("Aquario cheio\n");
        return;
    }
    strcpy(tabela[i].ident_aquario,aquario_ident);
    for (j = 0; j < total_aquario && strcmp(aquario_anterior,tab[j].ident) != 0; j++)
        ;
    tab[j].capacidade_atual--;
    for (x = 0; x < total_aquario && strcmp(tabela[i].ident_aquario,tab[x].ident) != 0; x++)
        ;
    tab[x].capacidade_atual++;
}
int main(void) {
   aquario *tab = NULL;
   int total_aquario = 0;
   peixe *tabela = NULL;
    int total_peixe = 0;
    int n;
    while (n|= 9){
    printf("Digite a operacao que deseja realizar\n"
            "1-adicionar aquario\n"
            "2-adicionar peixe\n"
            "3-eliminar aquario\n"
            "4-eliminar peixe\n"
            "5-Mostra todos aquarios\n"
            "6-Lista todos peixes\n"
            "7-Mostra peixe no aquario\n"
            "8-Tranfere peixe\n"
            "9-Terminar programa\n");
    scanf("%d",&n);
    switch (n) {
        case 1:
            tab =  adicionaAquario(tab,&total_aquario);
        break;
        case 2:
            tabela = adicionaPeixe(tabela,&total_peixe,tab,total_aquario);
        break;
        case 3:
            tab = eliminaAquario(tab,&total_aquario);
        break;
        case 4:
            tabela = eliminaPeixe(tabela,&total_peixe,tab,total_aquario);
        break;
        case 5:
            mostraTodosAquarios(tab,total_aquario);
        break;
        case 6:
            listaTodosPeixes(tabela,total_peixe);
        break;
        case 7:
            peixesNoAquario(tabela,total_peixe);
        break;
        case 8:
            transferePeixe(tabela,total_peixe,tab,total_aquario);
        break;
        case 9:
            printf("Programa encerrado\n");
        return 0;
        default:
            printf("Operacao invalida\n");
    }

    }
    return 0;
}
