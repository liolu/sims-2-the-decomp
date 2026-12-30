#include "m2c.h"

/* Builds in arg0 a two component vector from the two fixed point numbers pointed to by xValue and yValue. */
void Vec2_SetFromFx(void *arg0, s32 *xValue, s32 *yValue) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) *xValue;
    M2C_FIELD(arg0, s32 *, 4) = (s32) *yValue;
}
