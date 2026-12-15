void conta(int *t, int tam, int *np, int *ni, int *maior, int *pos){
    int i;
    *maior = t[0];
    *pos = 0;
    *np = 0;
    *ni = 0;

    for (i = 0; i < tam; i++) {
        if (t[i] > *maior) {
            *maior = t[i];
            *pos = i+1;
        }
        if (t[i] % 2 == 0) {
            (*np)++;
        } else {
            (*ni)++;
        }
    }
}

int main() {
    int tam = 5;
    int t[] = {1, 2, 3, 4, 5};
    int np, ni, maior, pos;

    conta(t, tam, &np, &ni, &maior, &pos);

    printf("Número de pares: %d\n", np);
    printf("Número de ímpares: %d\n", ni);
    printf("Maior número: %d\n", maior);
    printf("Posição do maior número: %d\n", pos);

    return 0;
}