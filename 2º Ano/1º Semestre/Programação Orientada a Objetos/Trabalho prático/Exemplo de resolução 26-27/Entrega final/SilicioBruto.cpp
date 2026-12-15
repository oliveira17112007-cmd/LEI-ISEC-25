#include "SilicioBruto.h"
#include "SilicioPuro.h"
#include "Settings.h"

SilicioBruto::SilicioBruto()
    : MateriaPrima("Silicio bruto", 's', Settings::valor_silicio_bruto) {
}

Item* SilicioBruto::duplica() const { return new SilicioBruto(*this); }

// O silicio bruto transforma-se em silicio puro.
Item* SilicioBruto::refina() const { return new SilicioPuro(); }
