#include "m2c.h"
#include "nds_regs.h"

/* Returns the VRAM address of the tiles of background 1 of the sub screen, computed from register 0x0400100a (step
 * of 0x4000 bytes). */
s32 G2S_GetBG1CharPtr(void) {
    return (((s32) (*(u16 *) REG_BG1CNT_SUB & 0x3C) >> 2) << 0xE) + HW_BG_VRAM_SUB;
}
