/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK fftsg_rftbsub(s32, void *, s32, s32);
M2C_UNK fftsg_rftfsub(s32, void *, s32, s32);
M2C_UNK fftsg_cftbsub(s32, void *, void *, s32, s32);
M2C_UNK fftsg_cftfsub(s32, void *, void *, s32, s32);
M2C_UNK fftsg_makect(s32, void *, s32);
M2C_UNK fftsg_makewt(s32, void *, s32);

/* Real Fourier transform of size points: negative direction = inverse, otherwise forward; the data in data is
 * replaced. Used by the Bink audio. */
void fftsg_rdft(s32 size, s32 direction, void *data, void *workArea, s32 twiddles) {
    s32 twiddleSize;
    s32 cosSize;
    s32 second;
    s32 first;

    twiddleSize = M2C_FIELD(workArea, s32 *, 0);
    if (size > (s32) (twiddleSize * 4)) {
        twiddleSize = size >> 2;
        fftsg_makewt(twiddleSize, workArea, twiddles);
    }
    cosSize = M2C_FIELD(workArea, s32 *, 4);
    if (size > (s32) (cosSize * 4)) {
        cosSize = size >> 2;
        fftsg_makect(cosSize, workArea, twiddles + (twiddleSize * 4));
    }
    if (direction >= 0) {
        if (size > 4) {
            fftsg_cftfsub(size, data, workArea + 8, twiddleSize, twiddles);
            fftsg_rftfsub(size, data, cosSize, twiddles + (twiddleSize * 4));
        } else if (size == 4) {
            fftsg_cftfsub(size, data, workArea + 8, twiddleSize, twiddles);
        }
        second                    = M2C_FIELD(data, s32 *, 4);
        first                     = M2C_FIELD(data, s32 *, 0);
        M2C_FIELD(data, s32 *, 0) = (s32) (first + second);
        M2C_FIELD(data, s32 *, 4) = (s32) (first - second);
        return;
    }
    M2C_FIELD(data, s32 *, 4) = (s32) ((s32) (M2C_FIELD(data, s32 *, 0) - M2C_FIELD(data, s32 *, 4)) >> 1);
    M2C_FIELD(data, s32 *, 0) = (s32) (M2C_FIELD(data, s32 *, 0) - M2C_FIELD(data, s32 *, 4));
    if (size > 4) {
        fftsg_rftbsub(size, data, cosSize, twiddles + (twiddleSize * 4));
        fftsg_cftbsub(size, data, workArea + 8, twiddleSize, twiddles);
        return;
    }
    if (size != 4) {
        return;
    }
    fftsg_cftbsub(size, data, workArea + 8, twiddleSize, twiddles);
}
