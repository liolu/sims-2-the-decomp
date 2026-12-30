#include "m2c.h"

extern M2C_UNK NNS_G3dGlb;

/* Sets the global specular (specular) and emission (emission) colors; useShininess enables the shininess table. */
void NNS_G3dGlbMaterialColorSpecEmi(s32 specular, s32 emission, s32 useShininess) {
    s32 shineFlag;

    if (useShininess != 0) {
        shineFlag = 1;
    } else {
        shineFlag = 0;
    }
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0x98) = (s32) (specular | (emission << 0x10) | (shineFlag << 0xF));
}
