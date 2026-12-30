#include "m2c.h"

/* Returns the length in bytes of the string str, without the final zero. */
s32 strlen(u8 *str) {
    s32 var_r2;
    u8 *var_r0;
    u8 temp_r1;

    var_r0 = str;
    var_r2 = -1;
    do {
        temp_r1 = *var_r0;
        var_r0 += 1;
        var_r2 += 1;
    } while (temp_r1 != 0);
    return var_r2;
}
