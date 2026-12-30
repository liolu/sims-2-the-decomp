/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void fftsg_makewt(s32 q, void *st, s32 *tmp);
void fftsg_makect(s32 n, void *st, s32 *p);
void fftsg_rftbsub(s32 n, s32 *buf, s32 r4, s32 *p);
void fftsg_cftbsub(s32 n, s32 *buf, void *st8, s32 q, s32 *tmp);
void fftsg_dctsub(s32 n, s32 *buf, s32 r4, s32 *p);
void fftsg_cftfsub(s32 n, s32 *buf, void *st8, s32 q, s32 *tmp);
void fftsg_rftfsub(s32 n, s32 *buf, s32 r4, s32 *p);

/* Cosine transform of size points: negative direction = DCT, otherwise inverse DCT; the data in data is replaced.
 * Used by the Bink audio. */
void fftsg_ddct(s32 size, s32 direction, s32 *data, s32 *workArea, s32 *twiddles) {
    s32 twiddleSize;
    s32 cosSize;
    s32 i;
    s32 last;
    s32 j;
    s32 a0;
    s32 a1;
    s32 m;
    s32 k;
    s32 ip;
    s32 fp;
    s32 x;
    s32 y;

    twiddleSize = workArea[0];
    if (size > (twiddleSize << 2)) {
        twiddleSize = size >> 2;
        fftsg_makewt(twiddleSize, workArea, twiddles);
    }
    cosSize = workArea[1];
    if (size > cosSize) {
        cosSize = size;
        fftsg_makect(size, workArea, twiddles + twiddleSize);
    }
    if (direction < 0) {
        j    = size - 1;
        last = data[j];
        for (i = size - 2; i >= 2; i -= 2) {
            m       = i - 1;
            k       = i + 1;
            fp      = data[i] - data[m];
            data[k] = fp;
            data[i] = data[i] + data[m];
        }
        data[1] = data[0] - last;
        data[0] = data[0] + last;
        if (size > 4) {
            fftsg_rftbsub(size, data, cosSize, twiddles + twiddleSize);
            fftsg_cftbsub(size, data, (void *) (workArea + 2), twiddleSize, twiddles);
        } else if (size == 4) {
            fftsg_cftbsub(size, data, (void *) (workArea + 2), twiddleSize, twiddles);
        }
    }
    fftsg_dctsub(size, data, cosSize, twiddles + twiddleSize);
    if (direction < 0) {
        return;
    }
    if (size > 4) {
        fftsg_cftfsub(size, data, (void *) (workArea + 2), twiddleSize, twiddles);
        fftsg_rftfsub(size, data, cosSize, twiddles + twiddleSize);
    } else if (size == 4) {
        fftsg_cftfsub(size, data, (void *) (workArea + 2), twiddleSize, twiddles);
    }
    a1      = data[1];
    a0      = data[0];
    data[0] = a0 + a1;
    last    = a0 - a1;
    for (i = 2; i < size; i += 2) {
        k       = i + 1;
        x       = data[i];
        y       = data[k];
        m       = i - 1;
        data[m] = x - y;
        data[i] = data[i] + data[k];
    }
    k       = size - 1;
    data[k] = last;
}
