/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GetTexSRTAnm_(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Computes into result the texture matrix animation of material matIndex at the current frame of anmObj. */
void NNSi_G3dAnmCalcNsBta(s32 result, s32 anmObj, s32 matIndex) {
    GetTexSRTAnm_(M2C_FIELD(anmObj, s32 *, 8), (s32) (u16) matIndex, (s32) M2C_FIELD(anmObj, s32 *, 0) >> 0xC, result);
    M2C_FIELD(result, s32 *, 0x10) = (s32) (M2C_FIELD(result, s32 *, 0x10) & ~0xC0000000);
    M2C_FIELD(result, s32 *, 0x10) = (s32) (M2C_FIELD(result, s32 *, 0x10) | 0x40000000);
    M2C_FIELD(result, s32 *, 0)    = (s32) (M2C_FIELD(result, s32 *, 0) | 8);
}
