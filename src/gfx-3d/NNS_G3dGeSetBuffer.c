#include "m2c.h"

extern s32 *data_02145f14;

/* Installs buffer as the geometry command buffer if none is set. */
void NNS_G3dGeSetBuffer(s32 *buffer) {
    if (data_02145f14 == NULL) {
        *buffer       = 0;
        data_02145f14 = buffer;
    }
}
