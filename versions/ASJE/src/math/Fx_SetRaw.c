#include "m2c.h"

/* Writes the raw value raw into dest without conversion (0x1000 is 1.0). */
void Fx_SetRaw(s32 *dest, s32 raw) {
    *dest = raw;
}
