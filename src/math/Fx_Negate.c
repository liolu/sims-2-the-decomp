#include "m2c.h"

/* Writes to result the negation of the fixed point number read from src. */
void Fx_Negate(s32 *result, s32 *src) {
    *result = 0 - *src;
}
