#include "m2c.h"

/* Library function: CPU copy in 16-bit units. */
void MIi_CpuCopy16(s32 source, s32 dest, s32 size) {
    s32 var_ip;

    var_ip = 0;
loop_1:
    if (var_ip < size) {
        u16 tmp                  = (u16) * (s16 *) (source + var_ip);
        *(s16 *) (dest + var_ip) = (s16) tmp;
        var_ip += 2;
        goto loop_1;
    }
}
