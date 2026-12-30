#include "m2c.h"

/* Detaches the texture keys from resource resTex and returns them in texKeyOut and tex4x4KeyOut. */
void NNS_G3dTexReleaseTexKey(void *resTex, s32 *texKeyOut, s32 *tex4x4KeyOut) {
    M2C_FIELD(resTex, u16 *, 0x10) = (u16) (M2C_FIELD(resTex, u16 *, 0x10) & ~1);
    M2C_FIELD(resTex, u16 *, 0x20) = (u16) (M2C_FIELD(resTex, u16 *, 0x20) & ~1);
    *texKeyOut                     = M2C_FIELD(resTex, s32 *, 8);
    M2C_FIELD(resTex, s32 *, 8)    = 0;
    *tex4x4KeyOut                  = M2C_FIELD(resTex, s32 *, 0x18);
    M2C_FIELD(resTex, s32 *, 0x18) = 0;
}
