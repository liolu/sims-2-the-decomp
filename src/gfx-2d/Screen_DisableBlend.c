#include "m2c.h"
#include "nds_regs.h"

extern s32 gScreen;

/* Turns off the blending effects of the current screen by zeroing BLDCNT. */
void Screen_DisableBlend(void) {
    M2C_FIELD(((gScreen << 0xC) + REG_DISPCNT), s16 *, 0x50) = 0;
}
