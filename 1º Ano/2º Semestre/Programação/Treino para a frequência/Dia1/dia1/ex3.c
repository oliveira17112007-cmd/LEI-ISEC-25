#include <stdio.h>
#include <string.h>

int contvogais(char a[]){
    int i,vogais=0;
    for (i=0;i!='\0';i++){
        if (a[i]=='a'){
            vogais++;
        }
        if (a[i]=='e'){
            vogais++;
        }
        if (a[i]=='i'){
            vogais++;
        }
        if (a[i]=='o'){
            vogais++;
        }
        if (a[i]=='u'){
            vogais++;
        }
    }
    return vogais;
}

#include <stdio.h>
#include <string.h>

int contespacos(char a[]){
    int i,espaco=0;
    for (i=0;a[i]!='\0';i++){
        if (a[i]==' '){
            espaco++;
        }
    }
    return espaco;
}