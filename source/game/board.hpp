// board.hpp — Logica PURA dello Snake: nessun accesso all'hardware.
// Comunica solo tramite eventi -> si può testare su PC e cambiare la grafica
// senza toccare le regole.
//
// Strutture dati, tutte O(1) per passo:
//  - grid_   : contenuto di ogni cella (1 byte) -> collisioni immediate
//  - ring_   : coda circolare delle celle del serpente -> testa/coda senza spostare memoria
//  - free_   : elenco delle celle libere -> nuova mela senza tentativi a vuoto
#pragma once
#include "engine/events.hpp"
#include "engine/random.hpp"
#include "game/direction.hpp"

// Codifica di una cella: bit 0-2 tipo | bit 3-4 direzione d'ingresso | bit 5-6 d'uscita
// Per gli oggetti: bit 3-7 = id oggetto.
namespace cellcode {
enum Kind : u8 { Empty = 0, Head = 1, Body = 2, Tail = 3, Item = 4, Wall = 5 };
constexpr u8 make(Kind k, Dir in = Dir::Right, Dir out = Dir::Right) {
    return u8(k | (u8(in) << 3) | (u8(out) << 5));
}
constexpr u8 item(int id) { return u8(Item | (id << 3)); }
constexpr Kind kind(u8 c) { return Kind(c & 7); }
constexpr Dir in(u8 c) { return Dir((c >> 3) & 3); }
constexpr Dir out(u8 c) { return Dir((c >> 5) & 3); }
constexpr int itemId(u8 c) { return c >> 3; }
} // namespace cellcode

class GameMode;

class Board {
public:
    static constexpr int W = 30, H = 19, CELLS = W * H;
    static constexpr int START_LENGTH = 3;

    enum class Step : u8 { Moved, Ate, Died, Full };

    void reset(const GameMode& mode, Rng& rng, const EventBus& bus);
    bool queueTurn(Dir d);          // max 2 svolte in coda, niente inversioni a 180°
    Step step();

    u8 at(int idx) const { return grid_[idx]; }
    int length() const { return length_; }
    Dir direction() const { return dir_; }
    void placeWall(int x, int y);   // per i GameMode con ostacoli

private:
    void set(int idx, u8 code);
    bool spawnItem();
    int pickItem();
    void freeAdd(int idx);
    void freeRemove(int idx);
    int headCell() const { int i = tail_ + length_ - 1; return ring_[i >= CELLS ? i - CELLS : i]; }

    u8 grid_[CELLS] = {};
    u16 ring_[CELLS] = {};
    u16 free_[CELLS] = {};
    u16 freePos_[CELLS] = {};
    int freeCount_ = 0;
    int tail_ = 0, length_ = 0;
    int grow_ = 0;
    Dir dir_ = Dir::Right;
    Dir turns_[2] = {};
    int turnCount_ = 0;

    const GameMode* mode_ = nullptr;
    Rng* rng_ = nullptr;
    const EventBus* bus_ = nullptr;
};
