// screen_shake.hpp — Scossone del campo quando il serpente muore.
// Esempio di funzionalità aggiunta SENZA toccare la logica: ascolta EV_DIED e basta.
#pragma once
#include "engine/events.hpp"

class ScreenShake final : public Listener {
public:
    void onEvent(const Event& e) override;
    void update();   // una volta per frame
private:
    int frames_ = 0;
};
