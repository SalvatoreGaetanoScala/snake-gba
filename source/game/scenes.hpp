// scenes.hpp — Le schermate del gioco. Ognuna è una Scene indipendente.
//
//   Splash ──> Title ──> Play ──push──> Pause ──pop──> Play
//                ^         └──push──> GameOver ──A──> Play (nuova partita)
//                └───────────────────────── START ────┘
#pragma once
#include "engine/events.hpp"
#include "engine/scene.hpp"
#include "game/context.hpp"

class SplashScene final : public Scene {
public:
    constexpr explicit SplashScene(Context& ctx) : ctx_(ctx) {}
    void enter() override;
    void exit() override;
    void update(const Input& in) override;
private:
    Context& ctx_;
    int timer_ = 0;
};

class TitleScene final : public Scene {
public:
    constexpr explicit TitleScene(Context& ctx) : ctx_(ctx) {}
    void enter() override;
    void update(const Input& in) override;
private:
    Context& ctx_;
    u32 timer_ = 0;
};

class PlayScene final : public Scene, public Listener {
public:
    constexpr explicit PlayScene(Context& ctx) : ctx_(ctx) {}
    void enter() override;
    void update(const Input& in) override;
    void onEvent(const Event& e) override;
    u16 score() const { return score_; }
    bool won() const { return won_; }
private:
    Context& ctx_;
    int stepTimer_ = 0;
    int level_ = 1;
    int eaten_ = 0;
    u16 score_ = 0;
    bool over_ = false;
    bool won_ = false;
    int overTimer_ = 0;
};

class PauseScene final : public Scene {
public:
    constexpr explicit PauseScene(Context& ctx) : ctx_(ctx) {}
    void enter() override;
    void exit() override;
    void update(const Input& in) override;
private:
    Context& ctx_;
};

class GameOverScene final : public Scene {
public:
    constexpr explicit GameOverScene(Context& ctx) : ctx_(ctx) {}
    void enter() override;
    void exit() override;
    void update(const Input& in) override;
private:
    Context& ctx_;
    int timer_ = 0;
};
