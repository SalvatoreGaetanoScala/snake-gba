// save.hpp — Salvataggio in SRAM (32 KB a 0x0E000000, accesso SOLO a 8 bit).
// Ogni blocco ha una firma di 4 byte e un checksum: dati corrotti = valori di default.
#pragma once
#include "hal/gba.hpp"

namespace save {
bool read(const char (&magic)[5], void* data, int size);
void write(const char (&magic)[5], const void* data, int size);
}
