#include "m2c.h"

/* Returns the address of entry matIndex in the material dictionary of texture pattern animation patAnm. */
s32 NNSi_G3dGetTexPatAnmDataByIdx(void *patAnm, s32 matIndex) {
    u16 idx = *(u16 *) ((u8 *) patAnm + 0x12);
    u8 *p   = (u8 *) patAnm + 0xc + idx;
    u16 v   = *(u16 *) p;
    return (s32) (p + 4) + v * matIndex;
}
