#include "m2c.h"

/* Stores in the texture resource resTex (field +0x2C) the VRAM key plttKey where its palette will be loaded. */
void NNS_G3dPlttSetPlttKey(void *resTex, s32 plttKey) {
    M2C_FIELD(resTex, s32 *, 0x2C) = plttKey;
}
