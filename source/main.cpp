// main.cpp — Avvio e loop principale a 60 fps sincronizzato sul VBlank.
//
//   VBlank: video::commit() (registri "ombra") + audio   |   frame: input -> logica
#include "engine/audio.hpp"
#include "engine/input.hpp"
#include "engine/video.hpp"
#include "game/app.hpp"
#include "hal/gba.hpp"
#include "hal/irq.hpp"

int main() {
    REG_WAITCNT = 0x4317;      // prefetch ROM: codice Thumb ~2x più veloce
    hal::initInterrupts();
    app::init();

    Input input;
    for (;;) {
        gba::vblankIntrWait(); // CPU in halt fino al VBlank
        video::commit();
        audio::update();
        input.poll();
        app::frame(input);
    }
}
