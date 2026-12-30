#include "m2c.h"

/* Fills a Vec3 with the three Fx32 components received: xValue = x, yValue = y, zValue = z. */
void Vec3_Set(void *vec, s32 *xValue, s32 *yValue, s32 *zValue) {
    M2C_FIELD(vec, s32 *, 0) = (s32) *xValue;
    M2C_FIELD(vec, s32 *, 4) = (s32) *yValue;
    M2C_FIELD(vec, s32 *, 8) = (s32) *zValue;
}
