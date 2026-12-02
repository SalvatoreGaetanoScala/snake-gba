#include "game/scenes.hpp"
#include "engine/video.hpp"
#include "game/board.hpp"
#include "game/board_renderer.hpp"
#include "game/game_events.hpp"
#include "game/items.hpp"
#include "game/modes.hpp"
#include "game/records.hpp"
#include "game/sfx.hpp"

using video::TextColor;
using namespace cellcode;

namespace {
constexpr u16 DIR_KEYS[4] = {KEY_RIGHT, KEY_UP, KEY_LEFT, KEY_DOWN};   // indice = Dir
constexpr int APPLES_PER_LEVEL = 5;

void blink(u32 timer, int row, const char* text, TextColor c = TextColor::White) {
    const u32 phase = timer & 31;
    if (phase == 1) video::textSmallCentered(row, text, c);
    else if (phase == 17) video::clearRows(row, 1);
}

void resetEffects() {
    video::shadow.bldcnt = 0;
    video::shadow.bldy = 0;
    video::shadow.playLayer = true;
}
} // namespace

// =================================================================== Splash
// Dissolvenza dal nero, nome dell'autore, dissolvenza al nero. A/START = salta.
void SplashScene::enter() {
    timer_ = 0;
    video::textClear();
    ctx_.renderer.clear();
    video::shadow.bldcnt = video::BLEND_DARKEN_ALL;
    video::shadow.bldy = 16;
    video::textSmallCentered(8, "AUTORE:");
    video::textSmallCentered(10, "SALVATORE GAETANO SCALA", TextColor::Yellow);
}

void SplashScene::exit() {
    video::textClear();
    resetEffects();
}

void SplashScene::update(const Input& in) {
    constexpr int FADE = 32, HOLD_END = 150, END = HOLD_END + FADE;
    if (in.pressed(KEY_A | KEY_START) && timer_ < HOLD_END) timer_ = HOLD_END;
    ++timer_;
    if (timer_ <= FADE)          video::shadow.bldy = u16(16 - timer_ / 2);
    else if (timer_ > HOLD_END)  video::shadow.bldy = u16((timer_ - HOLD_END) / 2);
    if (timer_ >= END) ctx_.scenes.replaceAll(ctx_.title);
}

// =================================================================== Titolo
void TitleScene::enter() {
    timer_ = 0;
    resetEffects();
    video::textClear();
    ctx_.renderer.clear();

    video::textBigCentered(3, "SNAKE", TextColor::Yellow);

    // Decorazione: un serpente che punta una mela, disegnato con gli stessi tile del gioco.
    const int y = 8;
    ctx_.renderer.drawCode(9, y, make(Tail, Dir::Right, Dir::Right));
    for (int x = 10; x < 18; ++x) ctx_.renderer.drawCode(x, y, make(Body, Dir::Right, Dir::Right));
    ctx_.renderer.drawCode(18, y, make(Head, Dir::Right));
    ctx_.renderer.drawCode(21, y, item(0));

    char buf[8];
    video::textSmall(9, 15, "RECORD");
    video::textSmall(16, 15, video::toDec(ctx_.records.best(), buf), TextColor::Yellow);
    video::textSmall(9, 17, "MODO");
    video::textSmall(14, 17, ctx_.mode.name(), TextColor::Yellow);
}

void TitleScene::update(const Input& in) {
    ++timer_;
    blink(timer_, 12, "PREMI START");
    if (in.pressed(KEY_START | KEY_A)) {
        ctx_.rng.seed(timer_ * 2654435761u ^ (u32(in.held) << 16) ^ 0x9E37u);
        Sfx::confirm();
        ctx_.scenes.replaceAll(ctx_.play);
    }
}

// =================================================================== Gioco
void PlayScene::enter() {
    resetEffects();
    video::textClear();
    stepTimer_ = 0;
    level_ = 1;
    eaten_ = 0;
    score_ = 0;
    over_ = won_ = false;
    overTimer_ = 0;
    ctx_.board.reset(ctx_.mode, ctx_.rng, ctx_.bus);
    ctx_.bus.emit(EV_GAME_START);
}

void PlayScene::update(const Input& in) {
    if (over_) {
        // Il serpente lampeggia, poi appare il Game Over.
        ++overTimer_;
        video::shadow.playLayer = ((overTimer_ >> 2) & 1) == 0 || overTimer_ > 48;
        if (overTimer_ == 60) ctx_.scenes.push(ctx_.gameOver);
        return;
    }

    if (in.pressed(KEY_START)) { ctx_.scenes.push(ctx_.pause); return; }

    for (int d = 0; d < 4; ++d)
        if (in.pressed(DIR_KEYS[d])) ctx_.board.queueTurn(Dir(d));

    if (++stepTimer_ >= ctx_.mode.stepFrames(level_)) {
        stepTimer_ = 0;
        const Board::Step r = ctx_.board.step();
        if (r == Board::Step::Died || r == Board::Step::Full) {
            over_ = true;
            won_ = r == Board::Step::Full;
        }
    }
}

void PlayScene::onEvent(const Event& e) {
    if (e.type != EV_ITEM_EATEN) return;
    const unsigned s = score_ + ITEMS[e.a].points * unsigned(level_);
    score_ = u16(s > 9999 ? 9999 : s);
    ctx_.bus.emit(EV_SCORE_CHANGED, score_);
    if (++eaten_ % APPLES_PER_LEVEL == 0 && level_ < 99) ctx_.bus.emit(EV_LEVEL_UP, u16(++level_));
}

// =================================================================== Pausa (overlay)
void PauseScene::enter() {
    video::shadow.bldcnt = video::BLEND_DARKEN_GAME;
    video::shadow.bldy = 9;
    video::textBigCentered(8, "PAUSA");
    video::textSmallCentered(11, "START PER RIPRENDERE");
}

void PauseScene::exit() {
    video::shadow.bldcnt = 0;
    video::shadow.bldy = 0;
    video::clearRows(8, 4);
}

void PauseScene::update(const Input& in) {
    if (in.pressed(KEY_START)) ctx_.scenes.pop();
}

// =================================================================== Game Over (overlay)
void GameOverScene::enter() {
    timer_ = 0;
    const PlayScene& play = *ctx_.play;
    const bool record = ctx_.records.submit(play.score());
    char buf[8];

    video::shadow.bldcnt = video::BLEND_DARKEN_GAME;
    video::shadow.bldy = 10;
    video::shadow.playLayer = true;
    video::clearRows(2, 18);
    if (play.won()) video::textBigCentered(3, "HAI VINTO!", TextColor::Yellow);
    else            video::textBigCentered(3, "GAME OVER", TextColor::Red);
    video::textSmallCentered(7, "PUNTI");
    video::textBigCentered(8, video::toDec(play.score(), buf), TextColor::Yellow);
    video::textSmallCentered(11, "RECORD");
    video::textBigCentered(12, video::toDec(ctx_.records.best(), buf), TextColor::Yellow);
    if (record) video::textSmallCentered(15, "NUOVO RECORD!", TextColor::Red);
}

void GameOverScene::exit() {
    video::textClear();
    resetEffects();
}

void GameOverScene::update(const Input& in) {
    ++timer_;
    if (timer_ < 30) return;   // evita di ripartire per sbaglio
    blink(u32(timer_), 17, "A: RIGIOCA   START: MENU");
    if (in.pressed(KEY_A)) ctx_.scenes.replaceAll(ctx_.play);
    else if (in.pressed(KEY_START)) ctx_.scenes.replaceAll(ctx_.title);
}
