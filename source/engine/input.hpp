// input.hpp — Lettura tasti una volta per frame, con rilevamento della pressione.
#pragma once
#include "hal/gba.hpp"

struct Input {
    u16 held = 0, prev = 0;
    void poll() { prev = held; held = u16(~REG_KEYINPUT & 0x03FF); }
    bool pressed(u16 keys) const { return (held & ~prev & keys) != 0; }
    bool down(u16 keys) const { return (held & keys) != 0; }
};
