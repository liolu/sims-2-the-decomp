/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_G3dGeFlushBuffer();
extern s32 data_02145f14;

/* Flushes the geometry command buffer, detaches it and returns it. */
s32 NNS_G3dGeReleaseBuffer(void) {
    s32 buffer;

    NNS_G3dGeFlushBuffer();
    buffer        = data_02145f14;
    data_02145f14 = 0;
    return buffer;
}
