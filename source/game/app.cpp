#include "game/app.hpp"
#include "engine/audio.hpp"
#include "engine/video.hpp"
#include "game/assets.hpp"
#include "game/board.hpp"
#include "game/board_renderer.hpp"
#include "game/hud.hpp"
#include "game/modes.hpp"
#include "game/records.hpp"
#include "game/scenes.hpp"
#include "game/screen_shake.hpp"
#include "game/sfx.hpp"

namespace {
// Tutti gli oggetti sono statici: dimensioni note a compile-time, zero heap.
EventBus bus;
SceneManager scenes;
Rng rng;
Board board;
WrapMode wrapMode;          // <- per un altro modo di gioco basta cambiare qui
Records records;
BoardRenderer renderer(board);
Hud hud(records);
Sfx sfx;
ScreenShake shake;

Context ctx{scenes, bus, rng, board, wrapMode, records, renderer};
SplashScene splash(ctx);
TitleScene title(ctx);
PlayScene play(ctx);
PauseScene pauseScene(ctx);
GameOverScene gameOver(ctx);

void loadGraphics() {
    using namespace assets;
    video::init(PALETTE, TEXT_YELLOW, TEXT_RED);
    video::loadTiles(T_BODY_H, BASE.data, BASE.count);
    video::loadTiles(T_BODY_V, BODY_V.data, 1);
    video::loadTiles(T_HEAD_U, HEAD_U.data, 1);
    video::loadTiles(T_TAIL_U, TAIL_U.data, 1);

    // Campo: barra HUD in alto + scacchiera blu scuro (disegnata una volta sola).
    for (int x = 0; x < 32; ++x) {
        *video::cell(video::SB_FIELD, x, 0) = T_HUD;
        for (int y = 1; y < 32; ++y)
            *video::cell(video::SB_FIELD, x, y) = ((x + y) & 1) ? T_FIELD_A : T_FIELD_B;
    }
}
} // namespace

namespace app {

void init() {
    loadGraphics();
    audio::init();
    records.load();

    ctx.title = &title;
    ctx.play = &play;
    ctx.pause = &pauseScene;
    ctx.gameOver = &gameOver;

    // L'ordine di iscrizione è l'ordine di consegna degli eventi.
    bus.subscribe(&renderer);
    bus.subscribe(&play);
    bus.subscribe(&hud);
    bus.subscribe(&sfx);
    bus.subscribe(&shake);

    scenes.replaceAll(&splash);
}

void frame(const Input& in) {
    scenes.update(in);
    shake.update();
}

} // namespace app
