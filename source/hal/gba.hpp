// gba.hpp — Hardware abstraction layer minimale per Game Boy Advance.
// Nessuna dipendenza da libgba/libtonc: solo registri, memoria, DMA e BIOS.
// Tutto è inline/macro: costo zero a runtime.
#pragma once
#include <cstdint>

using u8  = std::uint8_t;
using s8  = std::int8_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using uptr = std::uintptr_t;

#define REG16(a) (*reinterpret_cast<volatile u16*>(a))
#define REG32(a) (*reinterpret_cast<volatile u32*>(a))

// ---------------------------------------------------------------- Video
#define REG_DISPCNT   REG16(0x04000000)
#define REG_DISPSTAT  REG16(0x04000004)
#define REG_VCOUNT    REG16(0x04000006)
#define REG_BGCNT(n)  REG16(0x04000008 + 2 * (n))
#define REG_BGHOFS(n) REG16(0x04000010 + 4 * (n))
#define REG_BGVOFS(n) REG16(0x04000012 + 4 * (n))
#define REG_BLDCNT    REG16(0x04000050)
#define REG_BLDALPHA  REG16(0x04000052)
#define REG_BLDY      REG16(0x04000054)

constexpr u16 DCNT_MODE0   = 0x0000;
constexpr u16 DCNT_OBJ_1D  = 0x0040;
constexpr u16 DCNT_BG0     = 0x0100;
constexpr u16 DCNT_BG1     = 0x0200;
constexpr u16 DCNT_BG2     = 0x0400;
constexpr u16 DCNT_BG3     = 0x0800;
constexpr u16 DCNT_OBJ     = 0x1000;

constexpr u16 BG_PRIO(u16 p)     { return p & 3; }
constexpr u16 BG_CBB(u16 cb)     { return (cb & 3) << 2; }
constexpr u16 BG_SBB(u16 sb)     { return (sb & 31) << 8; }
constexpr u16 BG_SIZE_32x32      = 0x0000;
constexpr u16 BG_SIZE_64x32      = 0x4000;

// Voce di screenblock (mappa tile)
constexpr u16 SE_HFLIP = 0x0400;
constexpr u16 SE_VFLIP = 0x0800;

// ---------------------------------------------------------------- Memoria
#define MEM_BG_PAL   (reinterpret_cast<volatile u16*>(0x05000000))
#define MEM_OBJ_PAL  (reinterpret_cast<volatile u16*>(0x05000200))
#define MEM_CHAR(cb) (reinterpret_cast<volatile u32*>(0x06000000 + (cb) * 0x4000))
#define MEM_SCREEN(sb) (reinterpret_cast<volatile u16*>(0x06000000 + (sb) * 0x800))
#define MEM_OBJ_TILES (reinterpret_cast<volatile u32*>(0x06010000))
#define MEM_OAM      (reinterpret_cast<volatile u32*>(0x07000000))
#define MEM_SRAM     (reinterpret_cast<volatile u8*>(0x0E000000))

// ---------------------------------------------------------------- Input
#define REG_KEYINPUT REG16(0x04000130)
enum Key : u16 {
    KEY_A = 0x001, KEY_B = 0x002, KEY_SELECT = 0x004, KEY_START = 0x008,
    KEY_RIGHT = 0x010, KEY_LEFT = 0x020, KEY_UP = 0x040, KEY_DOWN = 0x080,
    KEY_R = 0x100, KEY_L = 0x200,
};

// ---------------------------------------------------------------- Interrupt
#define REG_IE       REG16(0x04000200)
#define REG_IF       REG16(0x04000202)
#define REG_WAITCNT  REG16(0x04000204)
#define REG_IME      REG16(0x04000208)
#define REG_IFBIOS   REG16(0x03007FF8)
#define REG_ISR_MAIN (*reinterpret_cast<void (* volatile*)()>(0x03007FFC))
constexpr u16 IRQ_VBLANK = 0x0001;
constexpr u16 DSTAT_VBL_IRQ = 0x0008;

// ---------------------------------------------------------------- Suono (canali DMG)
#define REG_SOUND1CNT_L REG16(0x04000060)
#define REG_SOUND1CNT_H REG16(0x04000062)
#define REG_SOUND1CNT_X REG16(0x04000064)
#define REG_SOUND2CNT_L REG16(0x04000068)
#define REG_SOUND2CNT_H REG16(0x0400006C)
#define REG_SOUND4CNT_L REG16(0x04000078)
#define REG_SOUND4CNT_H REG16(0x0400007C)
#define REG_SOUNDCNT_L  REG16(0x04000080)
#define REG_SOUNDCNT_H  REG16(0x04000082)
#define REG_SOUNDCNT_X  REG16(0x04000084)

// ---------------------------------------------------------------- DMA 3
#define REG_DMA3SAD REG32(0x040000D4)
#define REG_DMA3DAD REG32(0x040000D8)
#define REG_DMA3CNT REG32(0x040000DC)
constexpr u32 DMA_SRC_FIXED = 2u << 23;
constexpr u32 DMA_32        = 1u << 26;
constexpr u32 DMA_ENABLE    = 1u << 31;

#if !defined(__arm__)
#include <cstring>   // solo per il test harness su PC (tools/hosttest.cpp)
#endif

namespace gba {

// Copia `words` parole a 32 bit. La CPU resta ferma finché il DMA non finisce.
inline void dmaCopy32(volatile void* dst, const volatile void* src, u32 words) {
    REG_DMA3SAD = u32(uptr(src));
    REG_DMA3DAD = u32(uptr(dst));
    REG_DMA3CNT = words | DMA_32 | DMA_ENABLE;
#if !defined(__arm__)
    std::memmove((void*)dst, (const void*)src, words * 4);
#endif
}

// Riempie `words` parole a 32 bit con `value` (sorgente fissa).
inline void dmaFill32(volatile void* dst, u32 value, u32 words) {
    static volatile u32 fillValue;
    fillValue = value;
    REG_DMA3SAD = u32(uptr(&fillValue));
    REG_DMA3DAD = u32(uptr(dst));
    REG_DMA3CNT = words | DMA_32 | DMA_SRC_FIXED | DMA_ENABLE;
#if !defined(__arm__)
    for (u32 i = 0; i < words; ++i) static_cast<volatile u32*>(dst)[i] = value;
#endif
}

// BIOS: mette la CPU in halt fino al prossimo VBlank (risparmio batteria + 60 fps esatti).
inline void vblankIntrWait() {
#if defined(__thumb__)
    asm volatile("swi 0x05" ::: "r0", "r1", "r2", "r3", "memory");
#elif defined(__arm__)
    asm volatile("swi 0x050000" ::: "r0", "r1", "r2", "r3", "memory");
#endif
}

} // namespace gba
