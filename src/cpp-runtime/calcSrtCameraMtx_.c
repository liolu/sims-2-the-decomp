/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MTX_Concat43(M2C_UNK *, M2C_UNK *, M2C_UNK *);
M2C_UNK MTX_Inverse43(M2C_UNK *, M2C_UNK *);
M2C_UNK MTX_ScaleApply43(M2C_UNK *, M2C_UNK *, s32, s32, s32);
extern M2C_UNK NNS_G3dGlb;
extern M2C_UNK data_027e1e58;
extern M2C_UNK data_027e1ec8;
extern M2C_UNK data_027e1f3c;
extern M2C_UNK data_027e1f6c;

/* Library function: computes the camera SRT matrix. */
void calcSrtCameraMtx_(void) {
    MTX_Concat43(&data_027e1ec8, &data_027e1e58, &data_027e1f3c);
    MTX_ScaleApply43(&data_027e1f3c, &data_027e1f3c, M2C_FIELD(&NNS_G3dGlb, s32 *, 0xEC), M2C_FIELD(&NNS_G3dGlb, s32 *, 0xF0),
                     M2C_FIELD(&NNS_G3dGlb, s32 *, 0xF4));
    MTX_Inverse43(&data_027e1f3c, &data_027e1f6c);
}
