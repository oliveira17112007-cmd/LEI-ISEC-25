#include <stdio.h>


    float Quadrado (float n)
    {
        float quadrado;
        quadrado = n*n;

        return (quadrado);
    }
    int main(void) {

        float quad, numero;
        do {
            printf ("Indique um numero ");
            scanf("%f",&numero);
            if (numero !=0 ){
                quad = Quadrado (numero);
                printf("O quadrado do numero e: %.2f \n", quad);
            }

        }while (numero !=0);

    return 0;
}
