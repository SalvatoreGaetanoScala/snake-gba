#include "engine/audio.hpp"

namespace audio {
namespace {
constexpr u16 RESET = 0x8000;
constexpr u16 env(int vol, int step, int duty) { return u16((vol << 12) | (step << 8) | (duty << 6)); }

struct Note { u16 freq; u8 delay, volume, step; };
constexpr int QUEUE = 8;
Note queue[QUEUE];
int head = 0, count = 0, wait = 0;

void playNote(const Note& n) {
    REG_SOUND2CNT_L = env(n.volume, n.step, 2);
    REG_SOUND2CNT_H = RESET | n.freq;
}
} // namespace

void init() {
    REG_SOUNDCNT_X = 0x0080;   // master ON: va fatto prima degli altri registri
    REG_SOUNDCNT_L = 0xFF77;   // canali 1-4 a destra e sinistra, volume massimo
    REG_SOUNDCNT_H = 0x0002;   // PSG al 100%
}

void update() {
    if (!count) return;
    if (wait > 0) { --wait; return; }
    playNote(queue[head]);
    head = (head + 1) % QUEUE;
    if (--count) wait = queue[head].delay;
}

void note(u16 freq, int delay, int volume, int envStep) {
    if (count == QUEUE) return;
    if (!count) wait = delay;
    queue[(head + count) % QUEUE] = Note{freq, u8(delay), u8(volume), u8(envStep)};
    ++count;
}

void sweep(u16 startFreq, bool up, int volume, int envStep) {
    REG_SOUND1CNT_L = u16((2 << 4) | ((up ? 0 : 1) << 3) | 3);
    REG_SOUND1CNT_H = env(volume, envStep, 2);
    REG_SOUND1CNT_X = RESET | startFreq;
}

void noise(int volume, int envStep, int shift) {
    REG_SOUND4CNT_L = u16((volume << 12) | (envStep << 8));
    REG_SOUND4CNT_H = u16(RESET | (shift << 4) | 3);
}

} // namespace audio
