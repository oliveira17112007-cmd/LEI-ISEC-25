
#include "retangulo.h"
#include <stdio.h>

// Escreve as coordenadas dos 4 cantos do retangulo recebido como parâmetro
void printRet(ret r){
    ponto2D inf_direito, sup_direito, sup_esquerdo;
    inf_direito.x = r.canto.x + r.larg;
    inf_direito.y = r.canto.y;
    sup_direito.x = inf_direito.x;
    sup_direito.y = inf_direito.y + r.alt;
    sup_esquerdo.x = r.canto.x;
    sup_esquerdo.y = sup_direito.y;
    printPonto(r.canto);
    printPonto(inf_direito);
    printPonto(sup_direito);
    printPonto(sup_esquerdo);
}

// Inicializa os dados do retangulo referenciado pelo parâmetro recebido.
// O utilizador indica os valores
void initRet(ret* p){
    printf("Indique o canto\n");
    scanf("%d %d", &p -> canto.x, &p-> canto.y);
    printf("Indique a altura e a largura\n");
    scanf("%d %d", &p ->alt, &p->larg);

}

// Devolve a area do retangulo recebido como parâmetro
int areaR(ret r){
    int area;
    area = r.larg *r.alt;
    return area;
}

// Verifica se o ponto a se encontra dentro do retangulo r
// Devolve 1 se suceder, ou 0, caso contrario
int dentroR(ret r, ponto2D a){
    if (a.x > r.canto.x && a.x < r.canto.x + r.larg && a.y > r.canto.y && a.y < r.canto.y+r.alt) {
        return 1;
    }
    return 0;
}

// Verifica se os 2 retangulos recebidos como parametro se intersetam.
// Devolve 1 se suceder, ou 0, caso contrario
int overlap(ret r1, ret r2){
    if (r1.canto.x +r1.larg < r2.canto.x || r2.canto.x+r2.larg < r1.canto.x || r1.canto.y + r1.alt < r2.canto.y || r2.canto.y + r2.alt < r1.canto.y) {
        return 0;
    }
    return 1;
}