// records.hpp — Record salvato in SRAM.
#pragma once
#include "hal/gba.hpp"

class Records {
public:
    void load();
    bool submit(u16 score);   // true = nuovo record (e lo salva)
    u16 best() const { return best_; }
private:
    u16 best_ = 0;
};
