#include "m2c.h"

/* Zeroes the three components of an existing Vec3. */
void Vec3_Clear(void *vec) {
    M2C_FIELD(vec, s32 *, 0) = 0;
    M2C_FIELD(vec, s32 *, 4) = 0;
    M2C_FIELD(vec, s32 *, 8) = 0;
}
