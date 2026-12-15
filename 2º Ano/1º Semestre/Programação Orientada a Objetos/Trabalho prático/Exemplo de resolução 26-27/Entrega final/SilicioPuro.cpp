#include "SilicioPuro.h"
#include "Settings.h"

SilicioPuro::SilicioPuro()
    : ProdutoRefinado("Silicio puro", 'i', Settings::valor_silicio_puro) {
}

Item* SilicioPuro::duplica() const { return new SilicioPuro(*this); }
