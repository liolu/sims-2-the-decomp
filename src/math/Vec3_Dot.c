/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Stores in result the dot product of the two Fx32 Vec3 left and right. */
void Vec3_Dot(s32 *result, s32 *left, s32 *right) {
    s64 p1;
    s64 p2;
    s64 p3;
    s64 sum;
    p1      = (s64) left[1] * right[1];
    p2      = (s64) left[0] * right[0];
    p3      = (s64) left[2] * right[2];
    sum     = p2 + p1 + p3 + 0x800;
    *result = (s32) (sum >> 12);
}
