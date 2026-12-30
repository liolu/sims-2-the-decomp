#include "m2c.h"

extern M2C_UNK NNS_G3dGlb;

/* Sets the global polygon attributes: lights, mode, culling, polygon id, alpha and extra flags. */
void NNS_G3dGlbPolygonAttr(s32 lightMask, s32 polyMode, s32 cullMode, s32 polygonId, s32 alpha, s32 flags) {
    M2C_FIELD(&NNS_G3dGlb, s32 *, 0x9C) =
        (s32) (flags | (lightMask | (polyMode * 0x10) | (cullMode << 6)) | (polygonId << 0x18) | (alpha << 0x10));
}
