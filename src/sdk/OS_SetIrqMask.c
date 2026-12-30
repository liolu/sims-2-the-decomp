/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

/* Library function: sets the interrupt mask and returns the old one. */
s32 OS_SetIrqMask(s32 mask) {
    volatile u16 *ime = (volatile u16 *) REG_IME;
    volatile s32 *reg = (volatile s32 *) REG_IE;
    u16 saved;
    s32 old;
    saved = *ime;
    *ime  = 0;
    old   = *reg;
    *reg  = mask;
    (void) *ime;
    *ime = saved;
    return old;
}
