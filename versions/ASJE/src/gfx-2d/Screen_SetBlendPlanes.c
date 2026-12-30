#include "m2c.h"
#include "nds_regs.h"

extern s32 gScreen;

/* Enables blending on the current screen: firstPlanes is the first target planes, secondPlanes the second target
 * planes of BLDCNT. */
void Screen_SetBlendPlanes(s32 firstPlanes, s32 secondPlanes) {
    M2C_FIELD(((gScreen << 0xC) + REG_DISPCNT), s16 *, 0x50) = (s16) (firstPlanes | 0x40 | (secondPlanes << 8));
}
