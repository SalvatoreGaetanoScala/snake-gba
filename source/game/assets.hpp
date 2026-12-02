// assets.hpp — Palette e grafica del gioco (ASCII art -> tile a compile-time).
// Solo le direzioni "verso destra" sono disegnate: quelle "verso l'alto" sono
// ruotate dal compilatore, sinistra e basso si ottengono con i flip della mappa.
#pragma once
#include "engine/tiles.hpp"

namespace assets {
using tiles::rgb;

// ======================================================================= Palette
inline constexpr char LEGEND[] = ".KWabYyoRrpgnhmw";
inline constexpr u16 PALETTE[16] = {
    rgb(0x0B1A3A), // .  sfondo blu scuro (backdrop)
    rgb(0x050A1C), // K  contorno
    rgb(0xFFFFFF), // W  bianco (occhi, testo)
    rgb(0x10244F), // a  campo: blu A
    rgb(0x0B1A3A), // b  campo: blu B
    rgb(0xF8D020), // Y  serpente giallo
    rgb(0xFCF080), // y  serpente, riflesso
    rgb(0xC89A10), // o  serpente, ombra
    rgb(0xE02828), // R  mela rossa
    rgb(0xA01818), // r  mela, ombra
    rgb(0xFF9090), // p  mela, riflesso
    rgb(0x40C040), // g  foglia
    rgb(0x6A4020), // n  picciolo
    rgb(0x050C22), // h  barra HUD
    rgb(0x2A4A90), // m  linea HUD
    rgb(0x5A6A90), // w  muro (per modi futuri)
};
inline constexpr u16 TEXT_YELLOW = rgb(0xF8D020);
inline constexpr u16 TEXT_RED    = rgb(0xFF4040);

// ======================================================================= Tile
// corpo | curva | testa | coda | mela | campo A | campo B | HUD | muro
inline constexpr char ART[] =
    "........" "........" "..KKKK.." "........" "....ngg." "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "wwwwKwww"
    "KKKKKKKK" ".....KKK" "KKYWKYK." "....KKKK" ".KKKnKK." "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "wwwwKwww"
    "YYYYYYYY" "....KKYY" "YYYWKYYK" "..KKYYYY" "KRpRRRRK" "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "wwwwKwww"
    "yyyyyyyy" "...KYYyy" "yyyyyyYK" "KKyyyyyy" "KppRRRRK" "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "KKKKKKKK"
    "yyyyyyyy" "..KYyyyy" "yyyyyyYK" "KKyyyyyy" "KRRRRRRK" "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "Kwwwwwww"
    "YYYYYYYY" ".KKYyyYY" "YYYWKYYK" "..KKYYYY" "KRRRRRrK" "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "Kwwwwwww"
    "KKKKKKKK" ".KYyyYYK" "KKYWKYK." "....KKKK" ".KRRRrK." "aaaaaaaa" "bbbbbbbb" "hhhhhhhh" "Kwwwwwww"
    "........" ".KYyyYK." "..KKKK.." "........" "..KKKK.." "aaaaaaaa" "bbbbbbbb" "mmmmmmmm" "KKKKKKKK";
inline constexpr auto BASE = tiles::fromArt<72, 8>(ART, LEGEND);

inline constexpr auto BODY_V = tiles::rotateCCW(BASE, 0);
inline constexpr auto HEAD_U = tiles::rotateCCW(BASE, 2);
inline constexpr auto TAIL_U = tiles::rotateCCW(BASE, 3);

// Indici nel charblock 0 (0 = vuoto, 256+ = font dell'engine)
enum Tile : u16 {
    T_EMPTY = 0,
    T_BODY_H = 1, T_CORNER, T_HEAD_R, T_TAIL_R, T_APPLE, T_FIELD_A, T_FIELD_B, T_HUD, T_WALL,
    T_BODY_V, T_HEAD_U, T_TAIL_U,
    T_COUNT
};
static_assert(T_COUNT <= 256, "i tile del gioco devono stare sotto il font");

} // namespace assets
