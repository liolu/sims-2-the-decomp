/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK NNS_G3dGeFlushBuffer();
extern s32 data_02145a34;

/* Flushes the geometry command buffer, detaches it and returns it. */
s32 NNS_G3dGeReleaseBuffer(void) {
    s32 buffer;

    NNS_G3dGeFlushBuffer();
    buffer        = data_02145a34;
    data_02145a34 = 0;
    return buffer;
}
