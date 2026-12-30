#include "m2c.h"

/* Library function: CPU fill of a memory area with a 16-bit value. */
void MIi_CpuClear16(s16 value, s32 dest, s32 size) {
    s32 var_r3;

    var_r3 = 0;
loop_1:
    if (var_r3 < size) {
        *(s16 *) (dest + var_r3) = (s16) value;
        var_r3 += 2;
        goto loop_1;
    }
}
