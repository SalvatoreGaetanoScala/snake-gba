#include "game/modes.hpp"
#include "game/board.hpp"

bool WrapMode::advance(int& x, int& y, Dir d) const {
    x += dirX(d);
    y += dirY(d);
    if (x < 0) x = Board::W - 1; else if (x >= Board::W) x = 0;
    if (y < 0) y = Board::H - 1; else if (y >= Board::H) y = 0;
    return true;
}

int WrapMode::stepFrames(int level) const {
    // Livello 1: un passo ogni 9 frame (~6,7 celle/s). Minimo 3 frame (20 celle/s).
    const int f = 10 - level;
    return f < 3 ? 3 : f;
}
