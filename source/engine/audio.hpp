// audio.hpp — Canali PSG (DMG) del GBA + mini sequencer di note per il canale 2.
// Nessun mixer, nessun buffer: la CPU scrive solo qualche registro.
#pragma once
#include "hal/gba.hpp"

namespace audio {

void init();
void update();                                   // una volta per frame

// Frequenza in Hz -> valore del registro (f = 131072 / (2048 - n)).
constexpr u16 hz(int f) { return u16(2048 - 131072 / f); }

// Canale 1: onda quadra con sweep (glissando). up = true sale, false scende.
void sweep(u16 startFreq, bool up, int volume, int envStep);
// Canale 2: accoda una nota (suona dopo `delay` frame dalla precedente).
void note(u16 freq, int delay = 0, int volume = 10, int envStep = 2);
// Canale 4: rumore (esplosioni, colpi).
void noise(int volume, int envStep, int shift);

} // namespace audio
