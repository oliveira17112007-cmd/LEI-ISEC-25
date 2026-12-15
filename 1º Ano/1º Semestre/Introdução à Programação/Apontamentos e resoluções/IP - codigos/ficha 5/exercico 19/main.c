#include <stdio.h>
int Fatorial (int n) {
    int fatorial=1;
    for ( int i = n; i > 0; i--) {
        fatorial = fatorial * i;
    }
    return fatorial;
}
int main(void) {
    int num, fatorial_num;
    printf("Digite um numero\n");
    scanf("%d",&num);
    fatorial_num = Fatorial ( num );
    printf("%d ! = %d", num, fatorial_num);

    return 0;
}
