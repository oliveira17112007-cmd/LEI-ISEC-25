#include <stdio.h>
int MultiplosComuns (int n1, int n2) {
    int maior;
    if (n1 > n2)
        maior = n1;
    else
        maior = n2;
    for (int i = maior; i<=n1*n2 ; i++) {
        if (i % n1==0 && i % n2 ==0)
            return i;
    }
}
int main(void) {
    int num1, num2, mmc;
    do {
        printf("Indique dois numeros inteiros positivos \n");
        scanf("%d",&num1);
        scanf("%d",&num2);
    }while (num1 <= 0 || num2 <= 0);
    mmc = MultiplosComuns(num1,num2);
    printf("O MMC entre %d e %d e: %d ", num1,num2,mmc);

    return 0;
}
