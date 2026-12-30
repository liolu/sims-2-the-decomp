#include "m2c.h"

/* Texture matrix computation in 3ds Max format, "neutral translation and rotation" case of the gTexMtx3dsMaxFuncs
 * table: applies only the scale. */
void texmtxCalc_3dsMax_flagTR_(void *mtx, void *anm) {
    M2C_FIELD(mtx, s32 *, 0)    = (s32) M2C_FIELD(anm, s32 *, 0x18);
    M2C_FIELD(mtx, s32 *, 0x14) = (s32) M2C_FIELD(anm, s32 *, 0x1C);
    M2C_FIELD(mtx, s32 *, 4)    = 0;
    M2C_FIELD(mtx, s32 *, 0x30) = (s32) ((0x1000 - M2C_FIELD(anm, s32 *, 0x18)) * M2C_FIELD(anm, u16 *, 0x2C) * 8);
    M2C_FIELD(mtx, s32 *, 0x34) = (s32) ((0x1000 - M2C_FIELD(anm, s32 *, 0x1C)) * M2C_FIELD(anm, u16 *, 0x2E) * 8);
    M2C_FIELD(mtx, s32 *, 0x10) = 0;
}
