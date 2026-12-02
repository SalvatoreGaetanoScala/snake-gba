// hosttest.cpp — Test completo su PC LINUX: mappa gli indirizzi del GBA con mmap, esegue
// TUTTO il gioco (scene, eventi, grafica) con un autopilota e salva i frame come PPM
// usando una PPU software minimale (Mode 0, flip, priorità, blending di luminosità).
// Non funziona su macOS (indirizzi bassi riservati): lì usa tools/boardtest.cpp.
#include "engine/audio.hpp"
#include "engine/input.hpp"
#include "engine/video.hpp"
#include "game/app.hpp"
#include "game/assets.hpp"
#include <sys/mman.h>
#include <cstdio>
#include <cstdlib>
#include <string>

static void mapRegion(uptr addr, size_t size) {
    void* p = mmap((void*)addr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p != (void*)addr) { perror("mmap"); std::exit(1); }
}

static u32 fb[160][240];
static u32 rgb(u16 c) { return ((c & 31) << 19) | (((c >> 5) & 31) << 11) | (((c >> 10) & 31) << 3); }

static bool bgPixel(int bg, int x, int y, u16& color) {
    const u16 cnt = REG_BGCNT(bg);
    const int sx = (x + REG_BGHOFS(bg)) & 255, sy = (y + REG_BGVOFS(bg)) & 255;
    const u16 e = MEM_SCREEN((cnt >> 8) & 31)[(sy >> 3) * 32 + (sx >> 3)];
    int tx = sx & 7, ty = sy & 7;
    if (e & SE_HFLIP) tx = 7 - tx;
    if (e & SE_VFLIP) ty = 7 - ty;
    const int ci = (MEM_CHAR((cnt >> 2) & 3)[(e & 0x3FF) * 8 + ty] >> (tx * 4)) & 15;
    if (!ci) return false;
    color = MEM_BG_PAL[(e >> 12) * 16 + ci];
    return true;
}

static void render() {
    const u16 dcnt = REG_DISPCNT, bld = REG_BLDCNT, bldy = REG_BLDY > 16 ? 16 : REG_BLDY;
    for (int y = 0; y < 160; ++y)
        for (int x = 0; x < 240; ++x) {
            u16 c = MEM_BG_PAL[0]; int layer = 5; bool done = false;
            for (int p = 0; p < 4 && !done; ++p)
                for (int bg = 0; bg < 4 && !done; ++bg) {
                    if (!(dcnt & (DCNT_BG0 << bg)) || (REG_BGCNT(bg) & 3) != p) continue;
                    u16 col;
                    if (bgPixel(bg, x, y, col)) { c = col; layer = bg; done = true; }
                }
            const int mode = (bld >> 6) & 3;
            if ((mode == 2 || mode == 3) && (bld & (1 << layer))) {
                int r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
                if (mode == 2) { r += (31 - r) * bldy / 16; g += (31 - g) * bldy / 16; b += (31 - b) * bldy / 16; }
                else { r -= r * bldy / 16; g -= g * bldy / 16; b -= b * bldy / 16; }
                c = u16(r | (g << 5) | (b << 10));
            }
            fb[y][x] = rgb(c);
        }
}

static void save(const std::string& name) {
    render();
    FILE* f = fopen(name.c_str(), "wb");
    fprintf(f, "P6 240 160 255\n");
    for (auto& r : fb) for (u32 c : r) { fputc(c >> 16, f); fputc((c >> 8) & 255, f); fputc(c & 255, f); }
    fclose(f);
}

// ---------------------------------------------------------------- Autopilota (legge solo la VRAM)
static u16 playEntry(int x, int y) { return MEM_SCREEN(video::SB_PLAY)[(y + 1) * 32 + x]; }

static int autopilot(int& curDir) {
    using namespace assets;
    int hx = -1, hy = 0, ax = -1, ay = 0;
    for (int y = 0; y < 19; ++y)
        for (int x = 0; x < 30; ++x) {
            const u16 e = playEntry(x, y), t = e & 0x3FF;
            if (t == T_APPLE) { ax = x; ay = y; }
            if (t == T_HEAD_R) { hx = x; hy = y; curDir = (e & SE_HFLIP) ? 2 : 0; }
            if (t == T_HEAD_U) { hx = x; hy = y; curDir = (e & SE_VFLIP) ? 3 : 1; }
        }
    if (hx < 0 || ax < 0) return -1;
    static const int DX[4] = {1, 0, -1, 0}, DY[4] = {0, -1, 0, 1};
    int best = -1, bestDist = 1 << 30;
    for (int d = 0; d < 4; ++d) {
        if (d == ((curDir + 2) & 3)) continue;
        const int nx = (hx + DX[d] + 30) % 30, ny = (hy + DY[d] + 19) % 19;
        const u16 t = playEntry(nx, ny) & 0x3FF;
        if (t != 0 && t != T_APPLE) continue;
        int dx = abs(nx - ax), dy = abs(ny - ay);
        if (dx > 15) dx = 30 - dx;
        if (dy > 9) dy = 19 - dy;
        const int dist = dx + dy;
        if (dist < bestDist) { bestDist = dist; best = d; }
    }
    return best;
}

int main() {
    mapRegion(0x03000000, 0x8000);
    mapRegion(0x04000000, 0x1000);
    mapRegion(0x05000000, 0x1000);
    mapRegion(0x06000000, 0x18000);
    mapRegion(0x07000000, 0x1000);
    mapRegion(0x0E000000, 0x10000);

    app::init();
    Input input;
    static const u16 DIRKEY[4] = {KEY_RIGHT, KEY_UP, KEY_LEFT, KEY_DOWN};
    int curDir = 0, pressedLast = 0, games = 0;
    const int FRAMES = 6000;
    for (int f = 0; f < FRAMES; ++f) {
        video::commit();
        audio::update();
        u16 keys = 0;
        if (f == 250 || f == 2400) keys = KEY_START;           // titolo -> gioco ; pausa
        else if (f == 2440) keys = KEY_START;                   // riprendi
        else if (f > 260 && !pressedLast) {
            const int d = autopilot(curDir);
            if (d >= 0 && d != curDir) keys = DIRKEY[d];
        }
        if (f > 300 && f % 120 == 0) { keys |= KEY_A; }         // dal game over: rigioca
        pressedLast = keys != 0;
        REG_KEYINPUT = u16(~keys & 0x3FF);
        input.poll();
        app::frame(input);

        static const int SHOTS[] = {20, 90, 230, 700, 1500, 2420};
        for (int s : SHOTS) if (f == s) save("/tmp/snake_" + std::to_string(f) + ".ppm");
        const u16 go = MEM_SCREEN(video::SB_TEXT)[3 * 32 + 6];   // testo grande del game over
        if (go && f > 300 && games < 1) {
            static int seen = 0;
            if (++seen == 40) { save("/tmp/snake_gameover.ppm"); ++games; }
        }
    }
    volatile u8* sram = MEM_SRAM;
    printf("SRAM: %c%c%c%c record=%d\n", sram[0], sram[1], sram[2], sram[3], sram[4] | (sram[5] << 8));
}
