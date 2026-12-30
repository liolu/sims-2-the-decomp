/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Returns 1 if the extended background palettes (bit 0x40000000 of DISPCNT) are enabled on the current screen. */
s32 Bg_IsExtPaletteEnabled(void) {
    if (*(u32 *) (REG_DISPCNT + (gScreen << 0xC)) & 0x40000000) {
        return 1;
    }
    return 0;
}
