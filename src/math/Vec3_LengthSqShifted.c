/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Computes the squared length of a Vec3 with an extra shift shift that avoids overflow on large distances. */
void Vec3_LengthSqShifted(s32 *result, s32 *vec, s32 shift) {
    volatile s32 scratch[4];
    s32 a;
    s32 b;
    s32 c;
    shift += 12;
    c          = (s32) (((s64) vec[2] * vec[2]) >> shift);
    scratch[1] = c;
    scratch[3] = c;
    b          = (s32) (((s64) vec[1] * vec[1]) >> shift);
    scratch[0] = b;
    scratch[2] = b;
    a          = (s32) (((s64) vec[0] * vec[0]) >> shift);
    {
        s32 t   = a + b;
        *result = t + c;
    }
}
