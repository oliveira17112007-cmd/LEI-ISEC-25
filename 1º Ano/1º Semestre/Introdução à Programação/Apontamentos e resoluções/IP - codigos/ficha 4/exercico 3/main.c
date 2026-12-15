#include <stdio.h>
#define TP1 0.06
#define TP2 0.23
int main(void) {
    int tipo, num_produtos_1=0, num_produtos_2=0, num_total=0, total_pagar=0, total_s_iva=0, soma_iva2=0;
    float preco, preco1=0, preco2=0;
do {
    do {
        printf("Indique o tipo de artigo (1 ou 2)");
        scanf("%d",&tipo);
    }while ( tipo != 1 && tipo != 2);
    printf("Indique o preco sem iva");
    scanf("%f",&preco);
    if (tipo == 1) {
        num_produtos_1++;
        preco1 = preco1 + preco;
    }
    if (tipo == 2) {
        num_produtos_2++;
        preco2 = preco2 + preco;
    }
} while (preco > 0);
    printf("O numero total de produtos alimentares e: %d\n", num_produtos_1);
    printf("O numero total de produtos nao alimentares e: %d\n", num_produtos_2);
    printf("O numero total de produtos e: %d\n", num_produtos_1 + num_produtos_2);
    printf("O preco sem iva e: %.2f \n",preco1+preco2);
    printf("O preco com iva e %.2f\n", (preco1 + (preco1 * TP1)) + (preco2 + (preco2 * TP2)) );







    return 0;
}
