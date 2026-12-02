// video.hpp — PPU in Mode 0 + registri "ombra" + testo.
//
//  Layer  Uso                       Prio  Screenblock
//  BG0    gioco (serpente, mele)     1    28
//  BG1    campo (scacchiera blu)     2    29   statico
//  BG2    testo / HUD                0    30
//
// Durante il frame si scrivono solo le copie "ombra"; commit() le applica in VBlank.
#pragma once
#include "hal/gba.hpp"

namespace video {

constexpr int SB_PLAY = 28;
constexpr int SB_FIELD = 29;
constexpr int SB_TEXT = 30;

enum class TextColor : u8 { White = 0, Yellow = 1, Red = 2 };   // = banco di palette

struct Shadow {
    s16 scrollX = 0, scrollY = 0;   // applicato a BG0 + BG1 (es. scossone)
    u16 bldcnt = 0, bldy = 0;       // dissolvenze / oscuramento
    bool playLayer = true;          // BG0 visibile (lampeggio)
};
extern Shadow shadow;

// Carica la palette del gioco (16 colori) e i banchi colorati del testo.
void init(const u16 (&palette)[16], u16 yellow, u16 red);
void loadTiles(int firstTile, const u32* data, int count);
void commit();                      // da chiamare subito dopo VBlankIntrWait()

// Blending pronto all'uso
constexpr u16 BLEND_DARKEN_GAME = 0x0003 | (3 << 6);   // oscura BG0+BG1, testo escluso
constexpr u16 BLEND_DARKEN_ALL  = 0x003F | (3 << 6);   // dissolvenza in nero

// ------------------------------------------------------------------ Mappe
inline volatile u16* cell(int sb, int col, int row) { return MEM_SCREEN(sb) + row * 32 + col; }
void fillMap(int sb, u16 entry);

// ------------------------------------------------------------------ Testo (BG2)
void textClear();
void clearRows(int row, int count);
void textSmall(int col, int row, const char* s, TextColor c = TextColor::White);
void textBig(int col, int row, const char* s, TextColor c = TextColor::White);
void textSmallCentered(int row, const char* s, TextColor c = TextColor::White);
void textBigCentered(int row, const char* s, TextColor c = TextColor::White);
const char* toDec(unsigned n, char (&buf)[8]);   // numero -> testo, senza printf

} // namespace video
