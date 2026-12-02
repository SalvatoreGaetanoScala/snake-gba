// modes.hpp — Regole del campo come "strategia" intercambiabile.
// Nuovo modo (muri, ostacoli, a tempo...) = nuova classe che implementa GameMode.
#pragma once
#include "game/direction.hpp"

class Board;

class GameMode {
public:
    // Calcola la cella successiva. false = il serpente ha sbattuto (es. contro un bordo).
    virtual bool advance(int& x, int& y, Dir d) const = 0;
    // Frame tra un passo e l'altro: più è basso, più il serpente è veloce.
    virtual int stepFrames(int level) const = 0;
    // Preparazione del campo (es. piazzare muri). Di default: campo vuoto.
    virtual void setup(Board&) const {}
    virtual const char* name() const = 0;
protected:
    ~GameMode() = default;
};

// Modo scelto: i bordi non esistono, si esce da un lato e si rientra dall'altro.
class WrapMode final : public GameMode {
public:
    bool advance(int& x, int& y, Dir d) const override;
    int stepFrames(int level) const override;
    const char* name() const override { return "BORDI APERTI"; }
};
