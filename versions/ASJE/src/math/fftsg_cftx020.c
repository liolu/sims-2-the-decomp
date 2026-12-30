/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Two point complex FFT butterfly, applied in place to the four values of data. 8.24 fixed point Ooura library. */
void fftsg_cftx020(s32 *data) {
    s32 e   = data[0] - data[2];
    s32 g   = data[1] - data[3];
    data[0] = data[0] + data[2];
    data[1] = data[1] + data[3];
    data[2] = e;
    data[3] = g;
}
