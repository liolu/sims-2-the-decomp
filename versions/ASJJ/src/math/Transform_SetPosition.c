/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Copies the position position into the transform transform if it changed, then raises +0x64 so the matrix is
 * recomputed. */
void Transform_SetPosition(u8 *transform, u32 *position) {
    volatile s32 scratch[6];
    u32 *dst          = (u32 *) transform;
    volatile u32 *src = position;
    s32 changed;

    if (!((scratch[0] = dst[0], src[0] == dst[0]) && (scratch[1] = dst[1], src[1] == dst[1]) &&
          (scratch[2] = dst[2], src[2] == dst[2]))) {
        changed = 1;
    } else {
        changed = 0;
    }
    if (!changed) {
        return;
    }
    scratch[3]      = position[0];
    dst[0]          = position[0];
    scratch[4]      = position[1];
    dst[1]          = position[1];
    scratch[5]      = position[2];
    dst[2]          = position[2];
    transform[0x64] = 1;
}
