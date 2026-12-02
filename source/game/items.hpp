// items.hpp — Oggetti raccoglibili definiti come DATI, non come codice.
// Mela d'oro, mela avvelenata, bonus a tempo... = una riga in più qui (+ un tile).
#pragma once
#include "game/assets.hpp"

struct ItemDef {
    u16 tile;     // tile disegnato nel campo
    u8 points;    // punti base (moltiplicati per il livello)
    u8 growth;    // segmenti aggiunti al serpente
    u8 weight;    // probabilità relativa di comparire
};

inline constexpr ItemDef ITEMS[] = {
    {assets::T_APPLE, 1, 1, 100},   // 0: mela rossa
};
constexpr int ITEM_COUNT = int(sizeof(ITEMS) / sizeof(ITEMS[0]));

consteval int totalWeight() {
    int w = 0;
    for (const auto& it : ITEMS) w += it.weight;
    return w;
}
inline constexpr int ITEM_TOTAL_WEIGHT = totalWeight();
static_assert(ITEM_COUNT <= 32, "l'id oggetto occupa 5 bit nella cella");
