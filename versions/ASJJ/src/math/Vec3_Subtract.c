/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Stores in result the component by component difference left - right of two Vec3. */
void Vec3_Subtract(s32 *result, s32 *left, s32 *right) {
    volatile s32 scratch[3];
    s32 z;
    s32 y;
    s32 x;

    scratch[2] = right[2];
    z          = left[2] - right[2];
    scratch[1] = right[1];
    y          = left[1] - right[1];
    scratch[0] = right[0];
    x          = left[0] - right[0];
    result[0]  = x;
    result[1]  = y;
    result[2]  = z;
}
