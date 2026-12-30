#include "m2c.h"

/* Returns the name of texture texIndex of texture pattern animation patAnm. */
void *NNSi_G3dGetTexPatAnmTexNameByIdx(void *patAnm, s32 texIndex) {
    return patAnm + M2C_FIELD(patAnm, u16 *, 8) + (texIndex * 0x10);
}
