#include "m2c.h"

/* Returns the name of palette plttIndex of texture pattern animation patAnm. */
void *NNSi_G3dGetTexPatAnmPlttNameByIdx(void *patAnm, s32 plttIndex) {
    return patAnm + M2C_FIELD(patAnm, u16 *, 0xA) + (plttIndex * 0x10);
}
