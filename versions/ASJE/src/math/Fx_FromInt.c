#include "m2c.h"

/* Converts the integer value to Fx32 (12 bit shift) and stores it in dest. */
void Fx_FromInt(s32 *dest, s32 value) {
    *dest = value << 0xC;
}
