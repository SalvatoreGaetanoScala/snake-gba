// game_events.hpp — Tutti gli eventi del gioco. Per una funzionalità nuova:
// aggiungi qui un tipo, emettilo dove serve e iscrivi un Listener al bus.
#pragma once
#include "hal/gba.hpp"

enum GameEvent : u8 {
    EV_BOARD_RESET,    // campo svuotato
    EV_CELL_CHANGED,   // a = indice cella
    EV_ITEM_EATEN,     // a = id oggetto, b = indice cella
    EV_TURN,           // a = nuova direzione
    EV_DIED,
    EV_BOARD_FULL,     // campo pieno: vittoria
    EV_SCORE_CHANGED,  // a = punteggio
    EV_LEVEL_UP,       // a = livello
    EV_GAME_START,
};
