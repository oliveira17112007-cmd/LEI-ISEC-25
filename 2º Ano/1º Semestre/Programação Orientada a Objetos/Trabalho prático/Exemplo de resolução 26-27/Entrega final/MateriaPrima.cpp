#include "MateriaPrima.h"

MateriaPrima::MateriaPrima(const std::string& nomeItem, char simboloItem, int valorItem)
    : Item(nomeItem, simboloItem, valorItem) {
}

bool MateriaPrima::eMateriaPrima() const { return true; }
