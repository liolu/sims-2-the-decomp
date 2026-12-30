/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Reorders the eight complex results of a small inverse FFT by plain swaps in data. 8.24 fixed point Ooura
 * library. */
void fftsg_bitrv208neg(s32 *data) {
    s32 v2   = data[2];
    s32 v3   = data[3];
    s32 v4   = data[4];
    s32 v5   = data[5];
    s32 v6   = data[6];
    s32 v7   = data[7];
    s32 v8   = data[8];
    s32 v9   = data[9];
    s32 v10  = data[10];
    s32 v11  = data[11];
    s32 v12  = data[12];
    s32 v13  = data[13];
    s32 v14  = data[14];
    s32 v15  = data[15];
    data[2]  = v14;
    data[3]  = v15;
    data[4]  = v6;
    data[5]  = v7;
    data[6]  = v10;
    data[7]  = v11;
    data[8]  = v2;
    data[9]  = v3;
    data[10] = v12;
    data[11] = v13;
    data[12] = v4;
    data[13] = v5;
    data[14] = v8;
    data[15] = v9;
}
