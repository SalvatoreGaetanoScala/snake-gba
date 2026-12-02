// context.hpp — I "servizi" condivisi, passati alle scene per riferimento.
// Niente variabili globali sparse: ogni scena vede solo quello che c'è qui.
#pragma once
#include "engine/events.hpp"
#include "engine/random.hpp"
#include "engine/scene.hpp"

class Board;
class BoardRenderer;
class GameMode;
class Records;
class SplashScene;
class TitleScene;
class PlayScene;
class PauseScene;
class GameOverScene;

struct Context {
    SceneManager& scenes;
    EventBus& bus;
    Rng& rng;
    Board& board;
    const GameMode& mode;
    Records& records;
    BoardRenderer& renderer;
    // Scene (impostate in app::init)
    TitleScene* title = nullptr;
    PlayScene* play = nullptr;
    PauseScene* pause = nullptr;
    GameOverScene* gameOver = nullptr;
};
