#include <stdio.h>
void Triangulo(int h) {
    for (int i = 1; i <= h; i++) {
        for(int j = 0; j < i; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main(void) {
    int alt;
    printf("Indique a altura do triangulo \n");
    scanf("%d", &alt);
    Triangulo(alt);

    return 0;
}
