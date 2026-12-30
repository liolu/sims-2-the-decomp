#include "m2c.h"

/* Returns the size in bytes of the palette of a texture resource: field +0x30 multiplied by 8. */
s32 NNS_G3dPlttGetRequiredSize(void *resTex) {
    return M2C_FIELD(resTex, u16 *, 0x30) * 8;
}
