#include "hal/irq.hpp"
#include "hal/gba.hpp"

// Il BIOS chiama l'handler in modalità ARM: va compilato ARM e sta in IWRAM (veloce).
#if defined(__arm__)
__attribute__((target("arm"), section(".iwram"), noinline))
#endif
static void isrMain() {
    const u16 flags = REG_IF & REG_IE;
    REG_IFBIOS |= flags;   // richiesto da VBlankIntrWait()
    REG_IF = flags;        // acknowledge
}

namespace hal {
void initInterrupts() {
    REG_IME = 0;
    REG_ISR_MAIN = isrMain;
    REG_DISPSTAT = REG_DISPSTAT | DSTAT_VBL_IRQ;
    REG_IE = IRQ_VBLANK;
    REG_IME = 1;
}
} // namespace hal
