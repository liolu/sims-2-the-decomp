#include "m2c.h"

/* Bit reverses the eight complex results of a small forward FFT by plain swaps in data. 8.24 fixed point Ooura
 * library. */
void fftsg_bitrv208(s32 *data) {
    s32 a8;
    s32 a12;
    s32 a24;
    s32 a28;
    s32 a32;
    s32 a36;
    s32 a48;
    s32 a52;

    a8       = data[2];
    a12      = data[3];
    a24      = data[6];
    a28      = data[7];
    a36      = data[9];
    a48      = data[12];
    a52      = data[13];
    a32      = data[8];
    data[2]  = a32;
    data[3]  = a36;
    data[6]  = a48;
    data[7]  = a52;
    data[8]  = a8;
    data[9]  = a12;
    data[12] = a24;
    data[13] = a28;
}
