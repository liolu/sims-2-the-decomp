/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Copies the position of the depth slider (icon +0x30) to its second icon (+0x40), which follows it on screen. */
void MetalDetector_SyncSliderShadow(MetalDetector *display) {
    volatile s32 tmp[2];
    u8 *s       = display->unk_30;
    u8 *d       = display->unk_40;
    s32 *srcPos = (s32 *) (s + 0x50);
    s32 *dstPos = (s32 *) (d + 0x50);
    tmp[0]      = srcPos[0];
    dstPos[0]   = srcPos[0];
    tmp[1]      = srcPos[1];
    dstPos[1]   = srcPos[1];
}
