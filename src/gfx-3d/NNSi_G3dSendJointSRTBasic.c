/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 NNS_G3dGeBufferOP_N(M2C_UNK, void *, M2C_UNK);

/* Sends to the geometry engine the matrix commands for the joint result result: translation, rotation and scale. */
s32 NNSi_G3dSendJointSRTBasic(s32 *result) {
    s32 unitScale;
    s32 flags;

    flags = *result;
    if (!(flags & 4)) {
        if (!(flags & 2)) {
            NNS_G3dGeBufferOP_N(0x19, ((s8 *) result + 0x28), 0xC);
        } else {
            NNS_G3dGeBufferOP_N(0x1C, ((s8 *) result + 0x4C), 3);
        }
    } else if (!(flags & 2)) {
        NNS_G3dGeBufferOP_N(0x1A, ((s8 *) result + 0x28), 9);
    }
    unitScale = *result & 1;
    if (unitScale != 0) {
        return unitScale;
    }
    return NNS_G3dGeBufferOP_N(0x1B, ((s8 *) result + 4), 3);
}
