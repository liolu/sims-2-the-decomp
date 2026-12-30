/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Zeroes both Fx32 components of the 2D vector vec. */
void Vec2_SetZero(s32 *vec) {
    volatile s32 scratch[4];
    scratch[0] = 0;
    scratch[2] = 0;
    vec[1]     = 0;
    scratch[1] = vec[1];
    vec[0]     = vec[1];
}
