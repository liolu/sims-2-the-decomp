#include "m2c.h"

/* Detaches the palette key from the resource and returns it. */
s32 NNS_G3dPlttReleasePlttKey(void *resTex) {
    s32 plttKey;

    M2C_FIELD(resTex, u16 *, 0x32) = (u16) (M2C_FIELD(resTex, u16 *, 0x32) & ~1);
    plttKey                        = M2C_FIELD(resTex, s32 *, 0x2C);
    M2C_FIELD(resTex, s32 *, 0x2C) = 0;
    return plttKey;
}
