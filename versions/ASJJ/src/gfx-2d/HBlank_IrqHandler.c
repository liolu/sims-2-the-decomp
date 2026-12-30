/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern void (*gHBlankCallback)(s32);
extern u8 gScreen[];

/* HBlank interrupt handler: calls gHBlankCallback with the line number while the screen is being drawn (< 192). */
void HBlank_IrqHandler(void) {
    s32 vcount = *(volatile u16 *) REG_VCOUNT;
    if (vcount < 0xC0) {
        gHBlankCallback(vcount);
    }
    *(volatile u32 *) ((u32) gScreen + 0x3FF8) |= 2;
}
