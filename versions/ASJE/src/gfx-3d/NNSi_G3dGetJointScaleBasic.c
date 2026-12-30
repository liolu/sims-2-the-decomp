/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies the joint scale scale into result result, or flags the scale as unit if bit 4 of nodeFlags is set. */
void NNSi_G3dGetJointScaleBasic(void *result, void *scale, s32 arg2, s32 nodeFlags) {
    if (nodeFlags & 4) {
        M2C_FIELD(result, s32 *, 0) = (s32) (M2C_FIELD(result, s32 *, 0) | 1);
    } else {
        M2C_FIELD(result, s32 *, 4)   = (s32) M2C_FIELD(scale, s32 *, 0);
        M2C_FIELD(result, s32 *, 8)   = (s32) M2C_FIELD(scale, s32 *, 4);
        M2C_FIELD(result, s32 *, 0xC) = (s32) M2C_FIELD(scale, s32 *, 8);
    }
    M2C_FIELD(result, s32 *, 0) = (s32) (M2C_FIELD(result, s32 *, 0) | 0x18);
}
