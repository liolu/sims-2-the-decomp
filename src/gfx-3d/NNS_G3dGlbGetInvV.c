/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MTX_Inverse43(M2C_UNK *, M2C_UNK *);
extern M2C_UNK NNS_G3dGlb;
extern M2C_UNK data_027e1e58;
extern M2C_UNK data_027e1f0c;

/* Returns the inverse of the view matrix, computing it first if it is stale. */
M2C_UNK *NNS_G3dGlbGetInvV(void) {
    if (!(M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) & 8)) {
        MTX_Inverse43(&data_027e1e58, &data_027e1f0c);
        M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) = (s32) (M2C_FIELD(&NNS_G3dGlb, s32 *, 0xFC) | 8);
    }
    return &data_027e1f0c;
}
