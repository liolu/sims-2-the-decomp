/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Multiplies the 2D vector vec in place by the Fx32 number pointed to by factor. */
void Vec2_Scale(s32 *vec, s32 *factor) {
    volatile s32 scratch[6];
    s32 scale;
    s32 x;
    s32 y;

    scale      = *factor;
    scratch[5] = scale;
    scratch[3] = scale;
    scratch[4] = scale;
    x          = (s32) (((long long) vec[0] * scale + 0x800) >> 12);
    scratch[0] = x;
    y          = (s32) (((long long) vec[1] * scale + 0x800) >> 12);
    scratch[1] = y;
    vec[0]     = x;
    y          = scratch[1];
    scratch[2] = y;
    vec[1]     = y;
}
