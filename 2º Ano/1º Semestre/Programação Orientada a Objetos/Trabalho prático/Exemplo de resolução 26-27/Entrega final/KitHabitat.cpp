#include "KitHabitat.h"
#include "Settings.h"

KitHabitat::KitHabitat()
    : Item("Kit de habitat", 'k', Settings::valor_kit_habitat) {
}

Item* KitHabitat::duplica() const { return new KitHabitat(*this); }
