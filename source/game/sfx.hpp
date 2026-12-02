// sfx.hpp — Effetti sonori: ascolta gli eventi e suona. Nessuna dipendenza dalla logica.
#pragma once
#include "engine/events.hpp"

class Sfx final : public Listener {
public:
    void onEvent(const Event& e) override;
    static void confirm();   // suono dei menu
};
