#include "m2c.h"

/* Returns the size in bytes of the 4x4 compressed textures of a resource: field +0x1C multiplied by 8. */
s32 NNS_G3dTex4x4GetRequiredSize(void *resTex) {
    return M2C_FIELD(resTex, u16 *, 0x1C) * 8;
}
