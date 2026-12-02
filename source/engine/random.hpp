// random.hpp — RNG xorshift32: veloce, senza divisioni hardware nel generatore.
#pragma once
#include "hal/gba.hpp"

class Rng {
public:
    void seed(u32 s) { state_ = s ? s : 0x2545F491u; }
    u32 next() {
        u32 x = state_;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        return state_ = x;
    }
    // Intero in [0, n)
    u32 below(u32 n) { return next() % n; }
private:
    u32 state_ = 0x2545F491u;
};
