#include "m2c.h"
#include "nds_regs.h"

/* Returns the VRAM address of the tiles of background 0 of the sub screen, computed from register 0x04001008 (step
 * of 0x4000 bytes). */
s32 G2S_GetBG0CharPtr(void) {
    return (((s32) (*(u16 *) REG_BG0CNT_SUB & 0x3C) >> 2) << 0xE) + HW_BG_VRAM_SUB;
}
