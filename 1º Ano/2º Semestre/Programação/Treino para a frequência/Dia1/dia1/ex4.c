#include <stdio.h>
#include <string.h>

void printInv(char a[],int tam, char b[]){
    int i,j;
    for(i=tam;i!=0;i--){
        a[i]=b[j];
        j++;
    }
}


void printPal(char s[],int tam){
    int i;
    int tam=strlen(s);
    for(i=0;s[i]!='\0';i++){
        if(s[i]==' '){
            s[i]= '\n';
        }
    }
    puts(s);
}