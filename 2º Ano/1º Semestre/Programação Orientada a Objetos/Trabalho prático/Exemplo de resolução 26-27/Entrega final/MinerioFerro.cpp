#include "MinerioFerro.h"
#include "PlacaFerro.h"
#include "Settings.h"

MinerioFerro::MinerioFerro()
    : MateriaPrima("Minerio de ferro", 'f', Settings::valor_minerio_ferro) {
}

Item* MinerioFerro::duplica() const { return new MinerioFerro(*this); }

// O minerio de ferro transforma-se em placa de ferro.
Item* MinerioFerro::refina() const { return new PlacaFerro(); }
