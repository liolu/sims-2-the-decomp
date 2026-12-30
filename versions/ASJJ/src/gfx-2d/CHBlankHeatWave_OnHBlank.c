#include "m2c.h"
#include "nds_regs.h"
extern s32 gHBlankEffect;

/* On each line line, writes to the horizontal scroll of layer 0 (0x04000010) the offset read from the
 * gHBlankEffect table. */
void CHBlankHeatWave_OnHBlank(s32 line) {
    *(s16 *) REG_BG0HOFS = *(s16 *) (gHBlankEffect + (line * 2));
}
