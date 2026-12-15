#include <stdio.h>
int Validacao () {
    int num;
    do {
        printf (" Introduza um numero entre [100-999]: ");
        scanf("%d", &num);

    }while ( num <100 || num > 999);
}
int main(void) {
    
    return 0;
}
