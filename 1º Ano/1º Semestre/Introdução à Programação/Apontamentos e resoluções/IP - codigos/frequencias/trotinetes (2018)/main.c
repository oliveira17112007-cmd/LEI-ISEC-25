#include <stdio.h>

int main(void) {
    int carga, quantidade_carregar,contador_fichas=1, tempo_carga, total_carregar = 0;
    float media;
    do {
        do{
            printf ("Ficha %d - Introduza a quantidade a carregar (entre 20 e 50)", contador_fichas);
            scanf("%d",&quantidade_carregar);
        }while (quantidade_carregar < 20 || quantidade_carregar >50);
        tempo_carga = 1.35 * quantidade_carregar;
        total_carregar = total_carregar + quantidade_carregar;
        media = total_carregar/contador_fichas;
        printf("%d Wh (%d minutos), media %.2f \n", quantidade_carregar, tempo_carga, media);
        contador_fichas++;
        if (total_carregar + quantidade_carregar >200)
            printf("Quantidade indisponivel");
    } while(quantidade_carregar < 200 && contador_fichas <=5);



    return 0;
}
