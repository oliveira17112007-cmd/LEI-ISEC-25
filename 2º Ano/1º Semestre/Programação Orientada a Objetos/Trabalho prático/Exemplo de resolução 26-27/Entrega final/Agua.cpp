#include "Agua.h"
#include "Settings.h"

Agua::Agua()
    : ProdutoRefinado("Agua", 'a', Settings::valor_agua) {
}

Item* Agua::duplica() const { return new Agua(*this); }
