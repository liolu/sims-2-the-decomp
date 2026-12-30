#include "m2c.h"

/* Texture matrix computation in 3ds Max format, "neutral rotation and scale" case of the gTexMtx3dsMaxFuncs table:
 * applies only the translation. */
void texmtxCalc_3dsMax_flagRS_(void *mtx, void *anm) {
    M2C_FIELD(mtx, s32 *, 0)    = 0x1000;
    M2C_FIELD(mtx, s32 *, 0x14) = 0x1000;
    M2C_FIELD(mtx, s32 *, 4)    = 0;
    M2C_FIELD(mtx, s32 *, 0x30) = (s32) ((0 - M2C_FIELD(anm, s32 *, 0x24)) * M2C_FIELD(anm, u16 *, 0x2C) * 0x10);
    M2C_FIELD(mtx, s32 *, 0x34) = (s32) (M2C_FIELD(anm, s32 *, 0x28) * M2C_FIELD(anm, u16 *, 0x2E) * 0x10);
    M2C_FIELD(mtx, s32 *, 0x10) = 0;
}
