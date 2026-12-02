// boardtest.cpp — Test della SOLA logica (Board + WrapMode), senza hardware.
// Funziona su qualunque PC, anche macOS:
//   c++ -std=c++20 -Isource tools/boardtest.cpp source/game/board.cpp source/game/modes.cpp -o boardtest && ./boardtest
// Gioca migliaia di partite con mosse casuali e controlla a ogni passo che lo stato sia coerente.
#include "game/board.hpp"
#include "game/game_events.hpp"
#include "game/modes.hpp"
#include <cstdio>

using namespace cellcode;

struct Counter final : Listener {
    int eaten = 0, died = 0, cellEvents = 0;
    void onEvent(const Event& e) override {
        if (e.type == EV_ITEM_EATEN) ++eaten;
        if (e.type == EV_DIED) ++died;
        if (e.type == EV_CELL_CHANGED) ++cellEvents;
    }
};

static int failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { ++failures; std::printf("FALLITO: " __VA_ARGS__); std::printf("\n"); } } while (0)

static void checkInvariants(const Board& b, int game, int step) {
    int heads = 0, tails = 0, bodies = 0, items = 0;
    for (int i = 0; i < Board::CELLS; ++i) {
        switch (kind(b.at(i))) {
        case Head: ++heads; break;
        case Tail: ++tails; break;
        case Body: ++bodies; break;
        case Item: ++items; break;
        default: break;
        }
    }
    CHECK(heads == 1 && tails == 1, "partita %d passo %d: teste=%d code=%d", game, step, heads, tails);
    CHECK(bodies == b.length() - 2, "partita %d passo %d: corpo=%d lunghezza=%d", game, step, bodies, b.length());
    CHECK(items == 1, "partita %d passo %d: mele=%d", game, step, items);
}

int main() {
    WrapMode mode;
    Rng rng, moves;
    EventBus bus;
    Counter counter;
    bus.subscribe(&counter);
    Board board;
    long totalSteps = 0;
    int maxLen = 0;

    // 1) Il bordo si attraversa: 40 passi a destra su una riga vuota non uccidono.
    rng.seed(1);
    board.reset(mode, rng, bus);
    bool survived = true;
    for (int i = 0; i < 40; ++i)
        if (board.step() == Board::Step::Died) { survived = false; break; }
    // (una mela sulla riga può farlo crescere, ma su una riga di 30 celle non si morde)
    CHECK(survived, "attraversare il bordo destro non deve uccidere");

    // 2) Inversione a 180 gradi rifiutata, svolte doppie accodate.
    board.reset(mode, rng, bus);
    CHECK(!board.queueTurn(Dir::Left), "inversione a 180 gradi accettata");
    CHECK(board.queueTurn(Dir::Up) && board.queueTurn(Dir::Left), "doppia svolta non accodata");
    CHECK(!board.queueTurn(Dir::Down), "terza svolta accodata");

    // 3) Partite casuali con controllo degli invarianti a ogni passo.
    for (int game = 0; game < 2000; ++game) {
        rng.seed(u32(game + 7));
        moves.seed(u32(game * 31 + 3));
        board.reset(mode, rng, bus);
        for (int step = 0; step < 3000; ++step) {
            if (moves.below(4) == 0) board.queueTurn(Dir(moves.below(4)));
            const Board::Step r = board.step();
            ++totalSteps;
            if (r == Board::Step::Died || r == Board::Step::Full) break;
            checkInvariants(board, game, step);
            if (board.length() > maxLen) maxLen = board.length();
            if (failures > 5) return 1;
        }
    }

    std::printf("passi=%ld  mele=%d  morti=%d  lunghezza max=%d  eventi cella=%d\n",
                totalSteps, counter.eaten, counter.died, maxLen, counter.cellEvents);
    std::printf(failures ? "TEST FALLITI: %d\n" : "TUTTI I TEST OK\n", failures);
    return failures != 0;
}
