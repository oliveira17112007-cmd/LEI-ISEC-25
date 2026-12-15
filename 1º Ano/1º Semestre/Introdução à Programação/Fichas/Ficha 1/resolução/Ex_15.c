#include <stdio.h>

void main(void) 
{ 
    printf ("Insira o numero de lados do poligno:");
    int n;
    scanf ("%d", &n);
    printf ("Insira a medida do lado do poligno:");
    float l;
    scanf ("%f", &l);
    if (n==3) {
        printf ("Triangulo\n");
        float perimetro;
        perimetro = n*l;
        printf ("Perimetro: %.2f\n", perimetro);
    }
    if (n==4) {
        printf ("Quadrado\n");
        float area;
        area = l*l;
        printf ("Area: %.2f\n", area);
    }
    if (n==5) {
        printf ("Pentagono\n");
    }
}