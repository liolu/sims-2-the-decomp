#include "m2c.h"
#include "nds_regs.h"

/* Returns the VRAM address of the tile map of background 0 of the sub screen, computed from register 0x04001008
 * (step of 0x800 bytes). */
s32 G2S_GetBG0ScrPtr(void) {
    return (((s32) (*(u16 *) REG_BG0CNT_SUB & 0x1F00) >> 8) << 0xB) + HW_BG_VRAM_SUB;
}
