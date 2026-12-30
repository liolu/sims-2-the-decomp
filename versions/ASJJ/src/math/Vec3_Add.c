/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Stores in result the component by component sum of the Vec3 left and right. */
void Vec3_Add(s32 *result, s32 *left, s32 *right) {
    volatile s32 scratch[3];
    s32 c2;
    s32 c1;
    s32 c0;
    s32 o2;
    s32 o1;
    s32 o0;

    c2         = right[2];
    scratch[2] = c2;
    o2         = left[2] + c2;
    c1         = right[1];
    scratch[1] = c1;
    o1         = left[1] + c1;
    c0         = right[0];
    scratch[0] = c0;
    o0         = left[0] + c0;
    result[0]  = o0;
    result[1]  = o1;
    result[2]  = o2;
}
