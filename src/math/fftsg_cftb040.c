/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Four point inverse complex FFT, computed in place on the eight values of data. 8.24 fixed point Ooura library. */
void fftsg_cftb040(s32 *data) {
    s32 a   = data[0] + data[4];
    s32 c   = data[1] + data[5];
    s32 e   = data[0] - data[4];
    s32 g   = data[1] - data[5];
    s32 b   = data[2] + data[6];
    s32 h   = data[2] - data[6];
    s32 d   = data[3] + data[7];
    s32 f   = data[3] - data[7];
    data[0] = a + b;
    data[1] = c + d;
    data[4] = a - b;
    data[5] = c - d;
    data[2] = e + f;
    data[3] = g - h;
    data[6] = e - f;
    data[7] = g + h;
}
