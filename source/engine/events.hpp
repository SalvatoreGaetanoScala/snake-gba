// events.hpp — Bus di eventi (pattern Observer) senza heap.
// Chi produce un evento non sa chi lo ascolta: per aggiungere una funzionalità
// (suoni, effetti, statistiche...) basta un nuovo Listener iscritto al bus.
#pragma once
#include "hal/gba.hpp"

struct Event {
    u8 type;     // valori definiti dal gioco (game/game_events.hpp)
    u16 a = 0;
    u16 b = 0;
};

class Listener {
public:
    virtual void onEvent(const Event& e) = 0;
protected:
    ~Listener() = default;   // non virtuale: niente operator delete / heap
};

class EventBus {
public:
    static constexpr int MAX_LISTENERS = 12;

    void subscribe(Listener* l) {
        if (count_ < MAX_LISTENERS) listeners_[count_++] = l;
    }
    // Consegna immediata e in ordine di iscrizione: deterministico e senza code.
    void emit(const Event& e) const {
        for (int i = 0; i < count_; ++i) listeners_[i]->onEvent(e);
    }
    void emit(u8 type, u16 a = 0, u16 b = 0) const { emit(Event{type, a, b}); }

private:
    Listener* listeners_[MAX_LISTENERS] = {};
    int count_ = 0;
};
