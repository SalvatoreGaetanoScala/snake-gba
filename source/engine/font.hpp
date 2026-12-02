// font.hpp — Font 5x7 dichiarato come testo e trasformato a compile-time in:
//  - tile 8x8 con contorno (testo piccolo)
//  - blocchi 2x2 tile ingranditi con contorno (testo grande)
// Colori: indice 1 = contorno, indice 2 = riempimento (cambia con il banco di palette).
#pragma once
#include "engine/tiles.hpp"

namespace font {

struct Glyph { char ch; char rows[7][6]; };
inline constexpr Glyph FONT[] = {
    {'0', {" ### ", "#   #", "#  ##", "# # #", "##  #", "#   #", " ### "}},
    {'1', {"  #  ", " ##  ", "  #  ", "  #  ", "  #  ", "  #  ", " ### "}},
    {'2', {" ### ", "#   #", "    #", "   # ", "  #  ", " #   ", "#####"}},
    {'3', {"#####", "   # ", "  #  ", "   # ", "    #", "#   #", " ### "}},
    {'4', {"   # ", "  ## ", " # # ", "#  # ", "#####", "   # ", "   # "}},
    {'5', {"#####", "#    ", "#### ", "    #", "    #", "#   #", " ### "}},
    {'6', {"  ## ", " #   ", "#    ", "#### ", "#   #", "#   #", " ### "}},
    {'7', {"#####", "    #", "   # ", "  #  ", " #   ", " #   ", " #   "}},
    {'8', {" ### ", "#   #", "#   #", " ### ", "#   #", "#   #", " ### "}},
    {'9', {" ### ", "#   #", "#   #", " ####", "    #", "   # ", " ##  "}},
    {'A', {" ### ", "#   #", "#   #", "#####", "#   #", "#   #", "#   #"}},
    {'B', {"#### ", "#   #", "#   #", "#### ", "#   #", "#   #", "#### "}},
    {'C', {" ### ", "#   #", "#    ", "#    ", "#    ", "#   #", " ### "}},
    {'D', {"#### ", "#   #", "#   #", "#   #", "#   #", "#   #", "#### "}},
    {'E', {"#####", "#    ", "#    ", "#### ", "#    ", "#    ", "#####"}},
    {'F', {"#####", "#    ", "#    ", "#### ", "#    ", "#    ", "#    "}},
    {'G', {" ### ", "#   #", "#    ", "# ###", "#   #", "#   #", " ####"}},
    {'H', {"#   #", "#   #", "#   #", "#####", "#   #", "#   #", "#   #"}},
    {'I', {" ### ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", " ### "}},
    {'K', {"#   #", "#  # ", "# #  ", "##   ", "# #  ", "#  # ", "#   #"}},
    {'L', {"#    ", "#    ", "#    ", "#    ", "#    ", "#    ", "#####"}},
    {'M', {"#   #", "## ##", "# # #", "# # #", "#   #", "#   #", "#   #"}},
    {'N', {"#   #", "##  #", "# # #", "#  ##", "#   #", "#   #", "#   #"}},
    {'O', {" ### ", "#   #", "#   #", "#   #", "#   #", "#   #", " ### "}},
    {'P', {"#### ", "#   #", "#   #", "#### ", "#    ", "#    ", "#    "}},
    {'R', {"#### ", "#   #", "#   #", "#### ", "# #  ", "#  # ", "#   #"}},
    {'S', {" ####", "#    ", "#    ", " ### ", "    #", "    #", "#### "}},
    {'T', {"#####", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  "}},
    {'U', {"#   #", "#   #", "#   #", "#   #", "#   #", "#   #", " ### "}},
    {'V', {"#   #", "#   #", "#   #", "#   #", "#   #", " # # ", "  #  "}},
    {'W', {"#   #", "#   #", "#   #", "# # #", "# # #", "# # #", " # # "}},
    {'Y', {"#   #", "#   #", " # # ", "  #  ", "  #  ", "  #  ", "  #  "}},
    {'J', {"  ###", "    #", "    #", "    #", "    #", "#   #", " ### "}},
    {'Q', {" ### ", "#   #", "#   #", "#   #", "# # #", "#  # ", " ## #"}},
    {'X', {"#   #", "#   #", " # # ", "  #  ", " # # ", "#   #", "#   #"}},
    {'Z', {"#####", "    #", "   # ", "  #  ", " #   ", "#    ", "#####"}},
    {':', {"     ", "  #  ", "  #  ", "     ", "  #  ", "  #  ", "     "}},
    {'.', {"     ", "     ", "     ", "     ", "     ", "     ", "  #  "}},
    {'!', {"  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "     ", "  #  "}},
    {'-', {"     ", "     ", "     ", "#####", "     ", "     ", "     "}},
};
constexpr int GLYPH_COUNT = int(sizeof(FONT) / sizeof(FONT[0]));

// Bitmap con contorno: 1 = contorno (K), 2 = pieno (W). scale = 1 o 2.
template <int S>
consteval void rasterGlyph(const Glyph& g, int (&px)[S][S], int scale, int ox, int oy) {
    bool on[S][S] = {};
    for (int y = 0; y < S; ++y)
        for (int x = 0; x < S; ++x) {
            int gx = (x - ox), gy = (y - oy);
            if (gx < 0 || gy < 0) continue;
            gx /= scale; gy /= scale;
            if (gx < 5 && gy < 7 && g.rows[gy][gx] == '#') on[y][x] = true;
        }
    for (int y = 0; y < S; ++y)
        for (int x = 0; x < S; ++x) {
            if (on[y][x]) { px[y][x] = 2; continue; }
            bool edge = false;
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && ny >= 0 && nx < S && ny < S && on[ny][nx]) edge = true;
                }
            px[y][x] = edge ? 1 : 0;
        }
}

consteval u32 packRow(const int* row) {
    u32 r = 0;
    for (int x = 0; x < 8; ++x) r |= u32(row[x]) << (4 * x);
    return r;
}

consteval tiles::Tiles<GLYPH_COUNT> makeSmallFont() {
    tiles::Tiles<GLYPH_COUNT> t{};
    for (int i = 0; i < GLYPH_COUNT; ++i) {
        int px[8][8] = {};
        rasterGlyph<8>(FONT[i], px, 1, 1, 0);
        for (int y = 0; y < 8; ++y) t.data[i * 8 + y] = packRow(px[y]);
    }
    return t;
}

consteval tiles::Tiles<GLYPH_COUNT * 4> makeBigFont() {
    tiles::Tiles<GLYPH_COUNT * 4> t{};
    for (int i = 0; i < GLYPH_COUNT; ++i) {
        int px[16][16] = {};
        rasterGlyph<16>(FONT[i], px, 2, 3, 1);
        for (int q = 0; q < 4; ++q) {           // TL, TR, BL, BR
            int qx = (q & 1) * 8, qy = (q >> 1) * 8;
            for (int y = 0; y < 8; ++y) t.data[(i * 4 + q) * 8 + y] = packRow(&px[qy + y][qx]);
        }
    }
    return t;
}

inline constexpr auto FONT_SMALL = makeSmallFont();
inline constexpr auto FONT_BIG   = makeBigFont();

// ASCII -> indice glifo (0xFF = spazio / non presente), costruita a compile-time.
struct CharMap { u8 idx[128]; };
consteval CharMap makeCharMap() {
    CharMap m{};
    for (auto& v : m.idx) v = 0xFF;
    for (int i = 0; i < GLYPH_COUNT; ++i) m.idx[int(FONT[i].ch)] = u8(i);
    m.idx[int(' ')] = 0xFF;
    return m;
}
inline constexpr CharMap CHAR_MAP = makeCharMap();

// Posizione dei font nel charblock 0: i tile da 0 a 255 sono lasciati al gioco.
constexpr int T_FONT_SMALL = 256;
constexpr int T_FONT_BIG   = T_FONT_SMALL + FONT_SMALL.count;
static_assert(T_FONT_BIG + FONT_BIG.count <= 512, "font troppo grande per il charblock 0");

} // namespace font
