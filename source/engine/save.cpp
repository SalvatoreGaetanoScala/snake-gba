#include "engine/save.hpp"

// Emulatori e flashcart cercano questa stringa nella ROM per capire il tipo di salvataggio.
extern const char SAVE_TYPE_TAG[];
alignas(4) __attribute__((used)) const char SAVE_TYPE_TAG[] = "SRAM_V113";

namespace save {
namespace {
u8 checksum(const u8* p, int n) {
    u8 c = 0x5A;
    for (int i = 0; i < n; ++i) c = u8((c << 1 | c >> 7) ^ p[i]);
    return c;
}
void keepTag() {
    const char* volatile tag = SAVE_TYPE_TAG;   // impedisce al linker di scartarla
    (void)tag;
}
} // namespace

bool read(const char (&magic)[5], void* data, int size) {
    keepTag();
    volatile u8* sram = MEM_SRAM;
    for (int i = 0; i < 4; ++i)
        if (sram[i] != u8(magic[i])) return false;
    u8 buf[64];
    if (size > 64) return false;
    for (int i = 0; i < size; ++i) buf[i] = sram[4 + i];
    if (sram[4 + size] != checksum(buf, size)) return false;
    u8* out = static_cast<u8*>(data);
    for (int i = 0; i < size; ++i) out[i] = buf[i];
    return true;
}

void write(const char (&magic)[5], const void* data, int size) {
    volatile u8* sram = MEM_SRAM;
    const u8* in = static_cast<const u8*>(data);
    for (int i = 0; i < 4; ++i) sram[i] = u8(magic[i]);
    for (int i = 0; i < size; ++i) sram[4 + i] = in[i];
    sram[4 + size] = checksum(in, size);
}
} // namespace save
