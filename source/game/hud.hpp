// hud.hpp — Barra in alto: punti, livello, record. Si aggiorna solo sugli eventi.
#pragma once
#include "engine/events.hpp"
#include "game/records.hpp"

class Hud final : public Listener {
public:
    constexpr explicit Hud(const Records& records) : records_(records) {}
    void onEvent(const Event& e) override;
private:
    const Records& records_;
};
