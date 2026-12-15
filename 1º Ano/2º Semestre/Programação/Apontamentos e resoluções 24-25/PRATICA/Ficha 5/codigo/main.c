#include <stdio.h>
#include "ponto.h"
#include <math.h>
#include "retangulo.h"
int main(){

    ret r1,r2 = {{2,3},5,10};
    ponto2D p1 = {5,5};

    printRet(r2);
    initRet(&r1);
    printRet(r1);
    printf("Area %d\n",areaR(r1));
    printf("Dentro: %d\n",dentroR(r1,p1));
    return 0;
}
