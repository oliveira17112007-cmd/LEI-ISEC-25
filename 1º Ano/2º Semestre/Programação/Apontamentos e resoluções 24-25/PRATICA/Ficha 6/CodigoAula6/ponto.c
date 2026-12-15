
#include <stdio.h>
#include "ponto.h"

#include <math.h>

// Escreve as coordenadas do ponto recebido como parâmetro
void printPonto(ponto2D a){
    printf("Ponto: (%d,%d)\n", a.x, a.y);
}

// Inicializa as coordenadas do ponto referenciado pelo parâmetro recebido. O utilizador indica os valores
void initPonto(ponto2D* p){
    printf("Coordenadas:");
    scanf("%d %d",&p->x, &p->y);
}

// Recebe endereço de um ponto e valores para o deslocamento ao longo dos eixos
// Atualiza as coordenadas do ponto
void movePonto(ponto2D* p, int dx, int dy){
    p->x += dx;
    p->y += dy;
}

// Devolve o quadrante a que pertence o ponto recebido por parâmetro
int quadrante(ponto2D a){
    if (a.x > 0 && a.y > 0) {
        return 1;
    } if (a.x < 0 && a.y > 0) {
        return 2;
    } if (a.x < 0 && a.y < 0) {
        return 3;
    } if (a.x > 0 && a.y < 0) {
        return 4;
    }
    return -1;
}

// Recebe 3 pontos
// Devolve 1 se estiverem na mesma reta, 0 se não estiverem
int eReta(ponto2D a, ponto2D b, ponto2D c){
    int declive, ordenada;
    declive = (a.y - b.y )/(a.x - b.x);
    ordenada = a.y - declive*a.x;
    if (c.y == declive *c.x + ordenada) {
        return 1;
    }

    return 0;
}
float distEuclidiana ( ponto2D a, ponto2D b) {
    int quad_x,quad_y;
    float distancia;
    quad_x = (a.x - b.x)* (a.x - b.x);
    quad_y = (a.y - b.y)*(a.y-b.y);
    distancia = sqrt(quad_x-quad_y);
    return distancia;

}