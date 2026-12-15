#include <stdio.h>

void procuraDupla(int *tab, int tam, int *prim, int *seg) {
    int i;
    
    // 1. Inicialização Segura: Avaliamos logo os dois primeiros números
    if (tab[0] > tab[1]) {
        *prim = tab[0];
        *seg = tab[1];
    } else {
        *prim = tab[1];
        *seg = tab[0];
    }

    // 2. O ciclo arranca a partir da posição 2 (já que a 0 e a 1 estão tratadas)
    for(i = 2; i < tam; i++) {
        
        // Se bater o campeão absoluto...
        if(tab[i] > *prim) {
            *seg = *prim;   // A JOGADA CHAVE: O antigo 1º lugar é despromovido a 2º
            *prim = tab[i]; // O novo campeão assume o trono
        }
        // Se não bate o 1º, mas bate o 2º (e não é um empate com o 1º)
        if(tab[i] > *seg && tab[i] != *prim) {
            *seg = tab[i];
        }
    }
}

// A tua main intocável (está perfeita!)
int main(){
    int tam = 5;
    int tab[] = {1, 2, 3, 5, 4}; // Troquei a ordem para testar a lógica
    int prim, seg;

    procuraDupla(tab, tam, &prim, &seg);

    printf("Maior número: %d\n", prim);
    printf("Segundo maior número: %d\n", seg);

    return 0;
}