#include "m2c.h"

/* Returns the size in bytes of the normal textures of a resource: field +0x0C multiplied by 8. */
s32 NNS_G3dTexGetRequiredSize(void *resTex) {
    return M2C_FIELD(resTex, u16 *, 0xC) * 8;
}
