/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

/* Returns in result the squared length of a Vec3 in Fx32, the rounded sum of the squares of x, y and z. */
void Vec3_LengthSq(s32 *result, Vec *vec) {
    *result = (s32) (((s64) vec->x * vec->x + (s64) vec->y * vec->y + (s64) vec->z * vec->z + 0x800) >> 12);
}
