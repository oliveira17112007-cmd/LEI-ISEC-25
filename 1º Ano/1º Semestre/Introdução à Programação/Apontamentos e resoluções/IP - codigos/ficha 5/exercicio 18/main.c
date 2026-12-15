#include <stdio.h>
int ConversaoAscii (int lim1, int lim2) {
    printf("Codigo \t Caracter \n");
for (int i = lim1; i <= lim2; i++) {
    printf("%d \t %c\n", i, (char)i);
}
}
int main(void) {
    int lim_sup, lim_inf;
    do {
        printf("Indique dois limites: \n");
        scanf("%d", &lim_sup);
        scanf("%d", &lim_inf);
    } while ((lim_inf <0 || lim_sup > 255) || (lim_sup < 0 || lim_inf > 255) );
    ConversaoAscii(lim_sup,lim_inf);
    return 0;
}
