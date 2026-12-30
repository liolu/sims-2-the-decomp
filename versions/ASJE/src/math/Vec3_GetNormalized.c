/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Vec3_Normalize();

/* Copies a Vec3 into the result and scales it to length 1, without changing the original. */
void Vec3_GetNormalized(s32 *result, s32 *src) {
    volatile s32 scratch[3];
    s32 value;

    value      = src[0];
    scratch[0] = value;
    result[0]  = value;
    value      = src[1];
    scratch[1] = value;
    result[1]  = value;
    value      = src[2];
    scratch[2] = value;
    result[2]  = value;
    Vec3_Normalize(result, value);
}
