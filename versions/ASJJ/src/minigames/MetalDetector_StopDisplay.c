/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

extern u8 gPerspectiveBg;
extern u8 gScreen;
void Bg_StopPerspective(void *);
void Screen_ClearDisplayBits(s32);

/* Stops the detector's ground perspective, turns off display windows 0xA000 and resets the sub screen blending. */
void MetalDetector_StopDisplay(void) {
    s32 screenOffset;
    Bg_StopPerspective(&gPerspectiveBg);
    Screen_ClearDisplayBits(0xA000);
    screenOffset                          = *(s32 *) &gScreen << 12;
    *(s32 *) (REG_DISPCNT + screenOffset) = *(s32 *) (REG_DISPCNT + screenOffset) & ~0x800000;
    *(s16 *) REG_BLDCNT_SUB               = 0;
}
