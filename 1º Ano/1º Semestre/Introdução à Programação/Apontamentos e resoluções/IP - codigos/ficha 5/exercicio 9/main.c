#include <stdio.h>
int Arrendondamento_media (float num1, float num2 )
{
    float media, num_aprox, parte_decimal;
    int media_int;
    media = (num1+num2)/2;
    media_int = (int) media;
    parte_decimal = media - media_int;
    if (parte_decimal < 0.5)
        return (media_int);
  else
        return (media_int + 1);

}

int main(void) {
    float n1,n2;
    int maior_inteiro;
    printf("Indique um numero");
    scanf("%f",&n1);
    printf("Indique outro numero");
    scanf("%f",&n2);
    maior_inteiro = Arrendondamento_media(n1,n2);
    printf("A media e aproximadamente: %d ",maior_inteiro);
    return 0;
}
