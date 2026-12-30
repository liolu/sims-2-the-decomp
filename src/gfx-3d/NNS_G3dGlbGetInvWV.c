/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK calcSrtCameraMtx_(s32);
extern M2C_UNK NNS_G3dGlb;
extern M2C_UNK data_027e1f6c;

/* Returns the inverse of the world-view matrix, computing it first if it is stale. */
M2C_UNK *NNS_G3dGlbGetInvWV(void) {
    s32 cached;

    cached = M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) & 0x80;
    if (cached == 0) {
        calcSrtCameraMtx_(cached);
        M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) = (s32) (M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) | 0x80);
    }
    return &data_027e1f6c;
}
