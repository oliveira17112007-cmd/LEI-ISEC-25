#include "Gelo.h"
#include "Agua.h"
#include "Settings.h"

Gelo::Gelo()
    : MateriaPrima("Gelo", 'g', Settings::valor_gelo) {
}

Item* Gelo::duplica() const { return new Gelo(*this); }

// O gelo transforma-se em agua.
Item* Gelo::refina() const { return new Agua(); }
