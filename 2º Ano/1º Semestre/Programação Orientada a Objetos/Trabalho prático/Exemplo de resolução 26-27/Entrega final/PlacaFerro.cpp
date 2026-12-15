#include "PlacaFerro.h"
#include "Settings.h"

PlacaFerro::PlacaFerro()
    : ProdutoRefinado("Placa de ferro", 'p', Settings::valor_placa_ferro) {
}

Item* PlacaFerro::duplica() const { return new PlacaFerro(*this); }
