#include <stdio.h>

int main(void) {
    int quantidade_carregar, contador_fichas = 1, total_carregar = 0, tempo_carga;
    float media_carga;

    do {
        do {
            printf("Ficha %d - Introduza a quantidade (entre 20 a 50): ", contador_fichas);
            scanf("%d", &quantidade_carregar);
        } while (quantidade_carregar < 20 || quantidade_carregar > 50);

        total_carregar += quantidade_carregar;
        tempo_carga = (int)(quantidade_carregar * 1.35);
        media_carga = (float)total_carregar / contador_fichas;

        printf("%d Wh (%d minutos), media: %.2f\n", quantidade_carregar, tempo_carga, media_carga);

        contador_fichas++;

    } while (total_carregar < 200 && contador_fichas <= 5);

    return 0;
}
