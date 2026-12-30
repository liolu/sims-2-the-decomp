/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 fwrite(M2C_UNK, M2C_UNK, s32, s32);

/* MSL library function: write callback that sends formatted output to a file. */
s32 __FileWrite(s32 file, M2C_UNK buffer, s32 count) {
    s32 var_r5;

    var_r5 = file;
    if (count != fwrite(buffer, 1, count, var_r5)) {
        var_r5 = 0;
    }
    return var_r5;
}
