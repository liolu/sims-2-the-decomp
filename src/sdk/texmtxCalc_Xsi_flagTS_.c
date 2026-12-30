/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK FX_DivAsync(s32, s32);
s32 FX_GetDivResult();

/* Texture matrix computation in Softimage XSI format, "neutral translation and scale" case of the gTexMtxXsiFuncs
 * table: applies only the rotation. */
void texmtxCalc_Xsi_flagTS_(void *mtx, void *anm) {
    s32 temp_r4;
    s32 temp_r7;

    temp_r4 = M2C_FIELD(anm, u16 *, 0x2C) << 0xC;
    temp_r7 = M2C_FIELD(anm, u16 *, 0x2E) << 0xC;
    FX_DivAsync(temp_r7, temp_r4);
    M2C_FIELD(mtx, s32 *, 0)    = (s32) M2C_FIELD(anm, s16 *, 0x22);
    M2C_FIELD(mtx, s32 *, 0x14) = (s32) M2C_FIELD(anm, s16 *, 0x22);
    M2C_FIELD(mtx, s32 *, 4)    = (s32) ((s32) (M2C_FIELD(anm, s16 *, 0x20) * FX_GetDivResult()) >> 0xC);
    FX_DivAsync(temp_r4, temp_r7);
    M2C_FIELD(mtx, s32 *, 0x30) = (s32) (M2C_FIELD(anm, u16 *, 0x2C) * M2C_FIELD(anm, s16 *, 0x20) * 0x10);
    M2C_FIELD(mtx, s32 *, 0x34) = (s32) ((0 - M2C_FIELD(anm, u16 *, 0x2E)) * (M2C_FIELD(anm, s16 *, 0x22) - 0x1000) * 0x10);
    M2C_FIELD(mtx, s32 *, 0x10) = (s32) ((s32) ((0 - M2C_FIELD(anm, s16 *, 0x20)) * FX_GetDivResult()) >> 0xC);
}
