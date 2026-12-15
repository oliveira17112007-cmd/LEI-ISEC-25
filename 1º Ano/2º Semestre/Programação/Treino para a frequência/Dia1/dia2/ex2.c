#include <stdio.h>

// A tua função intocável (está excelente)
int limpaNegativos(int *tab, int tam){
    int i, nums = 0;
    for(i = 0; i < tam; i++){
        if(tab[i] < 0){
            tab[i] = 0;
            nums++;
        }
    }
    return nums;
}

int main(){
    int tam = 5;
    int tab[] = {1, 2, 3, -2, -1};
    int i;
    int nums = limpaNegativos(tab, tam);
    
    printf("Tabela limpa: ");
    for(i = 0; i < tam; i++){
        printf("%d ", tab[i]);
    }
    
    printf("\nForam alterados %d numeros.\n", nums);
    
    return 0;
}