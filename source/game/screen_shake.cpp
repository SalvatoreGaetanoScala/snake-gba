#include "game/screen_shake.hpp"
#include "engine/video.hpp"
#include "game/game_events.hpp"

void ScreenShake::onEvent(const Event& e) {
    if (e.type == EV_DIED) frames_ = 20;
}

void ScreenShake::update() {
    if (frames_ <= 0) { video::shadow.scrollX = video::shadow.scrollY = 0; return; }
    --frames_;
    const s16 amp = s16(frames_ > 10 ? 3 : (frames_ > 4 ? 2 : 1));
    video::shadow.scrollX = (frames_ & 2) ? amp : s16(-amp);
    video::shadow.scrollY = (frames_ & 4) ? amp : s16(-amp);
}
