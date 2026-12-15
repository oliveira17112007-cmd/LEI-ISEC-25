#include <stdio.h>
#include <string.h>

void matriz(int mat[][3],int tam){
    int i,j;
    for(i=0;i<tam;i++){
        for(j=0;j<tam;j++){
            mat[i][j]=(i+j)*(i+j);
        }
    }
}

void matriz(int mat[][3],int tam){
    int i,j;
    for(i=0;i<tam;i++){
        for(j=0;j<tam;j++){
            if(j==0){
              mat[i][j] = i;
            }
            if(j==1){
              mat[i][j] = i*i;
            }
            if(j==2){
              mat[i][j] = i*i*i;
            }
        }
    }
}