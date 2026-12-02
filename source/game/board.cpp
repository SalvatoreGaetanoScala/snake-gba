#include "game/board.hpp"
#include "game/game_events.hpp"
#include "game/items.hpp"
#include "game/modes.hpp"

using namespace cellcode;

void Board::reset(const GameMode& mode, Rng& rng, const EventBus& bus) {
    mode_ = &mode;
    rng_ = &rng;
    bus_ = &bus;

    freeCount_ = 0;
    for (int i = 0; i < CELLS; ++i) { grid_[i] = Empty; freeAdd(i); }
    bus.emit(EV_BOARD_RESET);
    mode.setup(*this);

    // Serpente iniziale al centro, verso destra: coda - corpo - testa
    const int y = H / 2, x0 = W / 2 - 2;
    tail_ = 0;
    length_ = START_LENGTH;
    for (int i = 0; i < START_LENGTH; ++i) ring_[i] = u16(y * W + x0 + i);
    set(ring_[0], make(Tail, Dir::Right, Dir::Right));
    for (int i = 1; i < START_LENGTH - 1; ++i) set(ring_[i], make(Body, Dir::Right, Dir::Right));
    set(ring_[START_LENGTH - 1], make(Head, Dir::Right));

    dir_ = Dir::Right;
    turnCount_ = 0;
    grow_ = 0;
    spawnItem();
}

bool Board::queueTurn(Dir d) {
    const Dir last = turnCount_ ? turns_[turnCount_ - 1] : dir_;
    if (turnCount_ == 2 || d == last || d == opposite(last)) return false;
    turns_[turnCount_++] = d;
    return true;
}

Board::Step Board::step() {
    if (turnCount_) {
        dir_ = turns_[0];
        turns_[0] = turns_[1];
        --turnCount_;
        bus_->emit(EV_TURN, u16(dir_));
    }

    const int head = headCell();
    int x = head % W, y = head / W;
    if (!mode_->advance(x, y, dir_)) { bus_->emit(EV_DIED); return Step::Died; }
    const int next = y * W + x;

    // Collisione: la cella della coda è libera solo se la coda si sposta (non sta crescendo).
    const u8 target = grid_[next];
    const Kind k = kind(target);
    const bool tailMoves = grow_ == 0;
    if (k == Head || k == Body || k == Wall || (k == Tail && !tailMoves)) {
        bus_->emit(EV_DIED);
        return Step::Died;
    }

    if (tailMoves) {
        const int oldTail = ring_[tail_];
        if (++tail_ == CELLS) tail_ = 0;
        --length_;
        set(oldTail, Empty);
        const int newTail = ring_[tail_];
        set(newTail, make(Tail, Dir::Right, out(grid_[newTail])));
    } else {
        --grow_;
    }

    set(head, make(Body, in(grid_[head]), dir_));   // la vecchia testa diventa corpo
    int slot = tail_ + length_;
    if (slot >= CELLS) slot -= CELLS;
    ring_[slot] = u16(next);
    ++length_;
    set(next, make(Head, dir_));

    if (k != Item) return Step::Moved;

    const int id = itemId(target);
    grow_ += ITEMS[id].growth;
    bus_->emit(EV_ITEM_EATEN, u16(id), u16(next));
    if (!spawnItem()) { bus_->emit(EV_BOARD_FULL); return Step::Full; }
    return Step::Ate;
}

void Board::placeWall(int x, int y) { set(y * W + x, Wall); }

void Board::set(int idx, u8 code) {
    const bool wasFree = kind(grid_[idx]) == Empty;
    const bool isFree = kind(code) == Empty;
    if (wasFree && !isFree) freeRemove(idx);
    else if (!wasFree && isFree) freeAdd(idx);
    grid_[idx] = code;
    bus_->emit(EV_CELL_CHANGED, u16(idx));
}

bool Board::spawnItem() {
    if (!freeCount_) return false;
    set(free_[rng_->below(u32(freeCount_))], item(pickItem()));
    return true;
}

int Board::pickItem() {
    if constexpr (ITEM_COUNT == 1) return 0;
    int r = int(rng_->below(ITEM_TOTAL_WEIGHT));
    for (int i = 0; i < ITEM_COUNT; ++i) {
        if (r < ITEMS[i].weight) return i;
        r -= ITEMS[i].weight;
    }
    return 0;
}

// Lista delle celle libere: rimozione O(1) scambiando con l'ultimo elemento.
void Board::freeAdd(int idx) {
    free_[freeCount_] = u16(idx);
    freePos_[idx] = u16(freeCount_++);
}

void Board::freeRemove(int idx) {
    const int p = freePos_[idx];
    const u16 last = free_[--freeCount_];
    free_[p] = last;
    freePos_[last] = u16(p);
}
