/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies one room lighting light (u16 color, then a direction of three Fx32) from srcLight to dstLight. */
void RoomLight_CopyLight(u8 *dstLight, u8 *srcLight) {
    volatile s32 tmp[3];
    s32 v;
    *(u16 *) dstLight         = *(u16 *) srcLight;
    v                         = *(s32 *) (srcLight + 0x4);
    tmp[0]                    = v;
    *(s32 *) (dstLight + 0x4) = v;
    v                         = *(s32 *) (srcLight + 0x8);
    tmp[1]                    = v;
    *(s32 *) (dstLight + 0x8) = v;
    v                         = *(s32 *) (srcLight + 0xC);
    tmp[2]                    = v;
    *(s32 *) (dstLight + 0xC) = v;
}
