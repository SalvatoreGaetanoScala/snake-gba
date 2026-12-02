#include "engine/video.hpp"
#include "engine/font.hpp"

namespace video {

Shadow shadow;

namespace {
int length(const char* s) { int n = 0; while (s[n]) ++n; return n; }
u16 bank(TextColor c) { return u16(u16(c) << 12); }
} // namespace

void init(const u16 (&palette)[16], u16 yellow, u16 red) {
    REG_DISPCNT = 0;
    // Banco 0 = palette del gioco. Banchi 1 e 2 = copie con il colore del testo
    // cambiato: così lo stesso font esce bianco, giallo o rosso a costo zero.
    for (int b = 0; b < 3; ++b)
        for (int i = 0; i < 16; ++i) MEM_BG_PAL[b * 16 + i] = palette[i];
    MEM_BG_PAL[16 + 2] = yellow;
    MEM_BG_PAL[32 + 2] = red;

    volatile u32* base = MEM_CHAR(0);
    gba::dmaFill32(base, 0, 8);   // tile 0 = trasparente
    gba::dmaCopy32(base + font::T_FONT_SMALL * 8, font::FONT_SMALL.data, font::FONT_SMALL.count * 8);
    gba::dmaCopy32(base + font::T_FONT_BIG * 8, font::FONT_BIG.data, font::FONT_BIG.count * 8);

    fillMap(SB_PLAY, 0);
    fillMap(SB_FIELD, 0);
    fillMap(SB_TEXT, 0);

    REG_BGCNT(0) = BG_PRIO(1) | BG_CBB(0) | BG_SBB(SB_PLAY);
    REG_BGCNT(1) = BG_PRIO(2) | BG_CBB(0) | BG_SBB(SB_FIELD);
    REG_BGCNT(2) = BG_PRIO(0) | BG_CBB(0) | BG_SBB(SB_TEXT);
    commit();
}

void loadTiles(int firstTile, const u32* data, int count) {
    gba::dmaCopy32(MEM_CHAR(0) + firstTile * 8, data, u32(count) * 8);
}

void commit() {
    REG_DISPCNT = u16(DCNT_MODE0 | DCNT_BG1 | DCNT_BG2 | (shadow.playLayer ? DCNT_BG0 : 0));
    for (int bg = 0; bg < 2; ++bg) {
        REG_BGHOFS(bg) = u16(shadow.scrollX);
        REG_BGVOFS(bg) = u16(shadow.scrollY);
    }
    REG_BLDCNT = shadow.bldcnt;
    REG_BLDY = shadow.bldy;
}

void fillMap(int sb, u16 entry) { gba::dmaFill32(MEM_SCREEN(sb), u32(entry) | (u32(entry) << 16), 32 * 32 / 2); }

// ------------------------------------------------------------------ Testo
void textClear() { fillMap(SB_TEXT, 0); }

void clearRows(int row, int count) {
    gba::dmaFill32(MEM_SCREEN(SB_TEXT) + row * 32, 0, u32(count) * 32 / 2);
}

void textSmall(int col, int row, const char* s, TextColor c) {
    volatile u16* map = MEM_SCREEN(SB_TEXT) + row * 32;
    for (; *s && col < 32; ++s, ++col) {
        const u8 gi = font::CHAR_MAP.idx[u8(*s) & 127];
        map[col] = gi == 0xFF ? 0 : u16((font::T_FONT_SMALL + gi) | bank(c));
    }
}

void textBig(int col, int row, const char* s, TextColor c) {
    volatile u16* map = MEM_SCREEN(SB_TEXT);
    for (; *s && col < 31; ++s, col += 2) {
        const u8 gi = font::CHAR_MAP.idx[u8(*s) & 127];
        const bool blank = gi == 0xFF;
        const u16 t = u16((font::T_FONT_BIG + gi * 4) | bank(c));
        map[row * 32 + col]           = blank ? 0 : t;
        map[row * 32 + col + 1]       = blank ? 0 : u16(t + 1);
        map[(row + 1) * 32 + col]     = blank ? 0 : u16(t + 2);
        map[(row + 1) * 32 + col + 1] = blank ? 0 : u16(t + 3);
    }
}

void textSmallCentered(int row, const char* s, TextColor c) { textSmall((30 - length(s)) / 2, row, s, c); }
void textBigCentered(int row, const char* s, TextColor c)   { textBig((30 - 2 * length(s)) / 2, row, s, c); }

const char* toDec(unsigned n, char (&buf)[8]) {
    char* p = buf + 7;
    *p = 0;
    do { *--p = char('0' + n % 10); n /= 10; } while (n && p > buf);
    return p;
}

} // namespace video
