#include "engine.h"
#include "m2c.h"

extern M2C_UNK NNS_G3dGlb;

/* Sets the global diffuse (diffuse) and ambient (ambient) colors; setVtxColor sets the diffuse vertex color bit. */
void NNS_G3dGlbMaterialColorDiffAmb(s32 diffuse, s32 ambient, s32 setVtxColor) {
    s32 vtxFlag;

    if (setVtxColor != 0) {
        vtxFlag = 1;
    } else {
        vtxFlag = 0;
    }
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0x94) = (s32) (diffuse | (ambient << 0x10) | (vtxFlag << 0xF));
}
