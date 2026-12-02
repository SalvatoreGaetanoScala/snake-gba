#include "game/board_renderer.hpp"
#include "engine/video.hpp"
#include "game/assets.hpp"
#include "game/game_events.hpp"
#include "game/items.hpp"

using namespace assets;
using namespace cellcode;

namespace {
constexpr int ROW_OFFSET = 1;   // la riga 0 è dell'HUD

constexpr u16 oriented(u16 right, u16 up, Dir d) {
    switch (d) {
    case Dir::Right: return right;
    case Dir::Left:  return u16(right | SE_HFLIP);
    case Dir::Up:    return up;
    default:         return u16(up | SE_VFLIP);
    }
}

// Tabella codice cella -> voce di mappa (tile + flip), calcolata a compile-time.
struct Lut { u16 e[256]; };
consteval Lut makeLut() {
    Lut t{};
    for (int c = 0; c < 256; ++c) {
        const u8 code = u8(c);
        u16 v = 0;
        switch (kind(code)) {
        case Head: v = oriented(T_HEAD_R, T_HEAD_U, in(code)); break;
        case Tail: v = oriented(T_TAIL_R, T_TAIL_U, out(code)); break;
        case Body: {
            const Dir a = in(code), b = out(code);
            if (a == b) {
                v = (a == Dir::Right || a == Dir::Left) ? T_BODY_H : T_BODY_V;
            } else {
                // Curva: lati collegati = da dove arriva (opposto di a) e dove va (b).
                // Il tile base collega destra+basso; i flip coprono gli altri 3 casi.
                const Dir s1 = opposite(a);
                const bool left = s1 == Dir::Left || b == Dir::Left;
                const bool up = s1 == Dir::Up || b == Dir::Up;
                v = u16(T_CORNER | (left ? SE_HFLIP : 0) | (up ? SE_VFLIP : 0));
            }
            break;
        }
        case Item: v = itemId(code) < ITEM_COUNT ? ITEMS[itemId(code)].tile : 0; break;
        case Wall: v = T_WALL; break;
        default: v = 0; break;
        }
        t.e[c] = v;
    }
    return t;
}
inline constexpr Lut LUT = makeLut();
} // namespace

void BoardRenderer::onEvent(const Event& e) {
    if (e.type == EV_BOARD_RESET) {
        clear();
    } else if (e.type == EV_CELL_CHANGED) {
        const int idx = e.a;
        drawCode(idx % Board::W, idx / Board::W, board_.at(idx));
    }
}

void BoardRenderer::clear() { video::fillMap(video::SB_PLAY, 0); }

void BoardRenderer::drawCode(int x, int y, u8 code) {
    *video::cell(video::SB_PLAY, x, y + ROW_OFFSET) = LUT.e[code];
}
