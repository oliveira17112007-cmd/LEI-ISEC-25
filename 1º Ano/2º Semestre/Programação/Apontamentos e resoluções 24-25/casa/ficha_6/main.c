#include <stdio.h>
#include <string.h>
#include <time.h>
#define MAX 3
typedef struct {
    int horas;
    int minutos;
} tempo;
typedef struct {
    char nvoo [15];
    char companhia [15];
    char destino [15];
    tempo horario;
} voo;
// Estrutura auxiliar para guardar as componentes da hora
 tempo hora_atual(){
    time_t a;
    struct tm* b;
     tempo atual;
    time(&a);
    b = localtime(&a);
    atual.horas = b->tm_hour;
    atual.minutos = b->tm_min;
    return atual;
}
voo inicializaTab () {
    voo x;
    printf("Indique o nvoo:\n");
    scanf(" %14s",x.nvoo);
    printf("Indique o nome da companhia:\n");
    scanf(" %14s",x.companhia);
    printf("Indique a cidade de destino:\n");
    scanf(" %14s",x.destino);
    printf("Horas e Minutos:");
    scanf("%d %d",&x.horario.horas, &x.horario.minutos);
    return x;
}
void mostraTodos( voo tabela[], int n) {
    int i;
    if (n == 0) {
        printf("Tabela vazia\n");
        return;
    }
    for ( i = 0; i < n; i++) {
        printf("voo: %s \t companhia: %s \t destino: %s \n horario: %d %d\n",tabela[i].nvoo, tabela[i].companhia, tabela[i].destino, tabela[i].horario.horas, tabela[i].horario.minutos );
    }
}
int adicionaVoo(voo tab [], int *n) {
    if ( *n >= MAX) {
        printf("Tabela cheia!\n");
        return 0;
    }
    tab[*n] = inicializaTab();
    (*n)++;
    return 1;
}
void alteraHorario( voo tab[], int n) {
    int i, nova_hora, novos_minutos;
    char st[15];
    printf("Indique o numero do voo a alterar: \n");
    scanf("%s",st);
    for (i = 0; i < n && strcmp(st,tab[i].nvoo) != 0; i++)
        ;
    if (i == n) {
        printf("Voo nao existe");
        return;
    }
    printf("Indique o novo horaio: \n");
    scanf("%d %d", &nova_hora,&novos_minutos);
    tab[i].horario.horas = nova_hora;
    tab[i].horario.minutos = novos_minutos;
}
void adicionaVarios( voo tab[], int *total) {
    int num;
    printf("Indique quantos voos pretende adicionar:\n");
    scanf("%d",&num);
    for (int i = 0; i < num; i++) {
        adicionaVoo(tab,total);
    }
}
void mostraVoo( voo x) {
    printf("Num voo: %s\n",x.nvoo);
    printf("Companhia: %s\n", x.companhia);
    printf("Destino: %s\n",x.destino);
    printf("Horario: %d %d\n",x.horario.horas,x.horario.minutos);
}
void pesquisaVoo( voo tab[], int total) {
    int i;
    char st[15];
    printf("Indique o nvoo a pesquisar: \n");
    scanf("%s",st);
    if (total == 0) {
        printf("Nao existem voos");
        return;
    }
    for (i = 0; i < total && strcmp(st,tab[i].nvoo)!= 0; i++)
        ;
    if(i == total) {
        printf("Voo nao encontrado!\n");
        return;
    }
    mostraVoo(tab[i]);

}
int voosEm30Minutos( voo tab[], int total, tempo atual) {
    int contador = 0;
     for (int i = 0; i < total; i++) {
         int minutos_atual = atual.horas*60 + atual.minutos;
         int minutos_voo = tab[i].horario.horas*60 + tab[i].horario.minutos;
         int diferenca = (minutos_voo-minutos_atual+1440)%1440;
         if (diferenca > 0 && diferenca >= 30) {
             contador++;
             mostraVoo(tab[i]);
         }
     }
     return contador;
 }
void eliminaVoosPassados(voo tab[], int *total, tempo atual) {
     voo aux[MAX];
     int novo_total = 0;
     for (int i = 0; i < *total; i++) {
         int minutos_atual = atual.horas*60 + atual.minutos;
         int minutos_voo = tab[i].horario.horas*60 + tab[i].horario.minutos;
         if (minutos_voo > minutos_atual) {
                 aux[novo_total] = tab[i];
                 novo_total++;
         }
     }
     for (int i = 0; i < novo_total;i++) {
         tab[i] = aux[i];
     }
     *total = novo_total;
 }
int main(void) {
    voo tabela[MAX];
    int total = 0;
     int n;
     tempo t = hora_atual();
     printf("Digite a operacao que deseja realizar\n"
            "1-adicionar voos\n"
            "2-Alterar horario de um voo\n"
            "3-listar todos os voos\n"
            "4-procurar um voo\n"
            "5-atualizar tabela de voos\n"
            "6-pesquisar voos em 30 min\n"
            "7-terminar\n");
     scanf("%d",&n);
     switch (n) {
         case 1:
             adicionaVarios(tabela,&total);
            break;
         case 2:
             alteraHorario(tabela,total);
            break;
         case 3:
             mostraTodos(tabela, total);
            break;
         case 4:
             pesquisaVoo(tabela,total);
            break;
         case 5:
             eliminaVoosPassados(tabela, &total,t);
            break;
         case 6:
             voosEm30Minutos(tabela,total,t);
            break;
         case 7:
             printf("programa terminado\n");
            return 0;
         default:
             printf("Operacao invalida!\n");
     }

    return 0;
}
