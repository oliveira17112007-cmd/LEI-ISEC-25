#include "Simulador.h"

#include <cstdlib>
#include <ctime>

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    Simulador simulador;
    simulador.executar();
    return 0;
}
