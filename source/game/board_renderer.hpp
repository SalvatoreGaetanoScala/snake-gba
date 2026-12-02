// board_renderer.hpp — Traduce il contenuto delle celle in tile sul BG0.
// Ascolta EV_CELL_CHANGED: ridisegna SOLO le celle cambiate (2-4 per passo).
#pragma once
#include "engine/events.hpp"
#include "game/board.hpp"

class BoardRenderer final : public Listener {
public:
    constexpr explicit BoardRenderer(const Board& board) : board_(board) {}
    void onEvent(const Event& e) override;
    void clear();
    void drawCode(int x, int y, u8 code);   // disegno libero (es. decorazioni del titolo)
private:
    const Board& board_;
};
