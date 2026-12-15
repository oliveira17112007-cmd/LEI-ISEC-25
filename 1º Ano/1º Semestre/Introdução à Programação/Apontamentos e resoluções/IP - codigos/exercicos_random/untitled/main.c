#include <stdio.h>
#define N 12
void main(void) {
    int nota;
    for (int i = 10; i <= N;i++) {
        do {
            printf("Aluno %d", i);
            scanf("%d", &nota);
        }while (nota < 0);
    }
}
