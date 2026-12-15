#include <stdio.h>
void f1 (int *a, int tam,int v) {
    int i;
    for (i = 0; i < tam; i++) {
        if (a[i] < v) {
            printf("%d",a[i]);
        }
    }
}
int main(void) {
    int a[3][4] = {{2,4,6,8},{10,20,30,40},{12,14,16,18}};
    f1 (a[0],4,(*a[0])+2);
    f1(a[1]+1,2,a[1][3]);
    f1(a[2],3,*(a[2]+2));
    return 0;
}
