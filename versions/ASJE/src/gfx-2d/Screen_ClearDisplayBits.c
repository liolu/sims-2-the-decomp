#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Clears the mask bits of the current screen's DISPCNT register. */
void Screen_ClearDisplayBits(s32 mask) {
    s32 screenOffset;
    screenOffset                          = gScreen << 0xC;
    *(s32 *) (REG_DISPCNT + screenOffset) = (s32) (~mask & *(s32 *) (REG_DISPCNT + screenOffset));
}
