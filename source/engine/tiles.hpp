// tiles.hpp — Conversione ASCII art -> tile 4bpp A COMPILE-TIME (consteval).
// Il risultato è una costante in ROM: nessun tool esterno, nessun costo a runtime.
// Ogni carattere è un indice di palette: posizione nella "legend". '.' = 0 (trasparente).
#pragma once
#include "hal/gba.hpp"

namespace tiles {

consteval u16 rgb(u32 hex) {
    return u16(((hex >> 19) & 31) | (((hex >> 11) & 31) << 5) | (((hex >> 3) & 31) << 10));
}

template <int NT> struct Tiles {
    static constexpr int count = NT;
    u32 data[NT * 8];
};

void invalid_pixel_char(); // mai definita: usarla in consteval = errore di compilazione

consteval int lookup(const char* legend, char c) {
    if (c == '.' || c == ' ') return 0;
    for (int i = 0; legend[i]; ++i)
        if (legend[i] == c) return i;
    invalid_pixel_char();   // carattere non presente nella legend
    return 0;
}

// Immagine W x H (multipli di 8) -> tile 8x8 in ordine riga per riga.
template <int W, int H, unsigned N>
consteval Tiles<(W / 8) * (H / 8)> fromArt(const char (&art)[N], const char* legend) {
    static_assert(W % 8 == 0 && H % 8 == 0, "dimensioni non multiple di 8");
    static_assert(N == unsigned(W * H + 1), "l'arte non corrisponde a W x H");
    Tiles<(W / 8) * (H / 8)> t{};
    constexpr int TW = W / 8;
    for (int ty = 0; ty < H / 8; ++ty)
        for (int tx = 0; tx < TW; ++tx)
            for (int y = 0; y < 8; ++y) {
                u32 row = 0;
                for (int x = 0; x < 8; ++x)
                    row |= u32(lookup(legend, art[(ty * 8 + y) * W + tx * 8 + x])) << (4 * x);
                t.data[(ty * TW + tx) * 8 + y] = row;
            }
    return t;
}

constexpr int pixel(const u32* tile, int x, int y) { return int((tile[y] >> (4 * x)) & 15); }

// Ruota un tile di 90° in senso antiorario (es. testa "verso destra" -> "verso l'alto").
// Le altre direzioni si ottengono gratis con i flip H/V della mappa.
template <int NT>
consteval Tiles<1> rotateCCW(const Tiles<NT>& src, int index) {
    Tiles<1> t{};
    const u32* s = &src.data[index * 8];
    for (int y = 0; y < 8; ++y) {
        u32 row = 0;
        for (int x = 0; x < 8; ++x) row |= u32(pixel(s, 7 - y, x)) << (4 * x);
        t.data[y] = row;
    }
    return t;
}

} // namespace tiles
