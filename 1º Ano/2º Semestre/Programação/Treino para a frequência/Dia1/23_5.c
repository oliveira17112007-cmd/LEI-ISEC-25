typedef struct info dados; 
struct info{ 
int v[5]; 
int *p; 
float media; 
}; 

int processa(dados *tab, int tam, float limA, float limB){
    int i,soma,maoir=0;
    for(i=0;i<5;i++){
        if(tab[i]>maior){
            maior = tab[i];
            tab[i].p -> tab[i];
        }
        soma = soma + tab[i].v;
        tab[i].media = soma/5;
    }
    return limA;
}