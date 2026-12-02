#include "game/hud.hpp"
#include "engine/video.hpp"
#include "game/game_events.hpp"

namespace {
using video::TextColor;
constexpr int COL_SCORE = 7, COL_LEVEL = 16, COL_BEST = 26;

void number(int col, unsigned n, int width) {
    static constexpr char SPACES[] = "    ";
    char buf[8];
    video::textSmall(col, 0, &SPACES[4 - width]);      // pulisce il campo
    video::textSmall(col, 0, video::toDec(n, buf), TextColor::Yellow);
}
} // namespace

void Hud::onEvent(const Event& e) {
    switch (e.type) {
    case EV_GAME_START:
        video::clearRows(0, 1);
        video::textSmall(1, 0, "PUNTI");
        video::textSmall(12, 0, "LIV");
        video::textSmall(19, 0, "RECORD");
        number(COL_SCORE, 0, 4);
        number(COL_LEVEL, 1, 2);
        number(COL_BEST, records_.best(), 4);
        break;
    case EV_SCORE_CHANGED: number(COL_SCORE, e.a, 4); break;
    case EV_LEVEL_UP:      number(COL_LEVEL, e.a, 2); break;
    default: break;
    }
}
