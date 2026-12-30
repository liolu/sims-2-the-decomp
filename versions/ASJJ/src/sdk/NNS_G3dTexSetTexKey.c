#include "m2c.h"

/* Stores in the texture resource the non-null VRAM keys: texKey for the normal textures (+0x08), tex4x4Key for the
 * 4x4 textures (+0x18). */
void NNS_G3dTexSetTexKey(void *resTex, s32 texKey, s32 tex4x4Key) {
    if (texKey != 0) {
        M2C_FIELD(resTex, s32 *, 8) = texKey;
    }
    if (tex4x4Key != 0) {
        M2C_FIELD(resTex, s32 *, 0x18) = tex4x4Key;
    }
}
