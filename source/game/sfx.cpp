#include "game/sfx.hpp"
#include "engine/audio.hpp"
#include "game/game_events.hpp"

using audio::hz;

void Sfx::onEvent(const Event& e) {
    switch (e.type) {
    case EV_ITEM_EATEN:
        audio::note(hz(1047));
        audio::note(hz(1568), 3);
        break;
    case EV_LEVEL_UP:
        audio::note(hz(1047), 6);
        audio::note(hz(1319), 4);
        audio::note(hz(1568), 4);
        audio::note(hz(2093), 4, 12, 3);
        break;
    case EV_DIED:
        audio::noise(15, 3, 6);
        audio::sweep(1900, false, 12, 4);
        break;
    case EV_BOARD_FULL:
        audio::note(hz(1568), 0, 12, 4);
        audio::note(hz(2093), 8, 12, 6);
        break;
    default: break;
    }
}

void Sfx::confirm() { audio::sweep(1200, true, 10, 1); }
