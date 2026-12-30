#include "m2c.h"
#include "nds_regs.h"
extern s32 gScreen;

/* Replaces the layer and sprite visibility bits (0x1F00) of DISPCNT with planeBits. */
void Screen_SetVisiblePlanes(s32 planeBits) {
    s32 screenOffset;
    screenOffset                          = gScreen << 0xC;
    *(s32 *) (REG_DISPCNT + screenOffset) = (planeBits | (*(s32 *) (REG_DISPCNT + screenOffset) & ~0x1F00));
}
