#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

extern s32 gHBlankEffect;

/* At VBlank, enables window 0 and selects the finished offset table of the two (+6, 0x180 bytes each). */
void CHBlankHeatWave_OnVBlank(CHBlankHeatWave *self) {
    *(s32 *) REG_DISPCNT |= 0x2000;
    gHBlankEffect = ((self->frameCounter & 1) * 0x180) + ((u8 *) self + 6);
}
