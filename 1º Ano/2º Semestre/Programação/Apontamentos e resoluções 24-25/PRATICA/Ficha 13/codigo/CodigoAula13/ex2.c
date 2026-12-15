#include <stdio.h>

#include "banco.h"


int main(){
    int x,y;
    printFile("bancoA.dat");
    printDados("bancoA.dat");

   corrigeMorada("bancoA.dat", "Joana Ferreira", "Leiria");

    printFileInv("bancoA.dat");

    x = transfere("bancoA.dat", "Hugo Alves", "Ana Silva", 50);
    printf("\n%d",x);
    printDados("bancoA.dat");
    y = eliminaC("bancoA.dat", "Hugo Alves");
    printf("\n%d\n",y);
    printFile("bancoA.dat");
    //printFile("temp");

    return 0;
}