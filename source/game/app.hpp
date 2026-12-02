// app.hpp — Punto di montaggio: crea i moduli e li collega al bus degli eventi.
#pragma once
#include "engine/input.hpp"

namespace app {
void init();
void frame(const Input& in);   // una volta per frame, dopo il VBlank
}
