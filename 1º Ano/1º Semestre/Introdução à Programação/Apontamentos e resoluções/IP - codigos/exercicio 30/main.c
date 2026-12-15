#include <stdio.h>
#define TCA 0.052
#define TCB 0.018
int main(void) {
    float pa =500 , pb =1500, anos =0;
    do {
        pa=pa+(pa*TCA);
        pb=pb+(pb*TCB);
        anos= anos+1;
    }while(pa<pb);
        printf("Sao necessarios: %f",anos);
    return 0;
}
