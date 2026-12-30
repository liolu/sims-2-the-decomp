/* compiler: 1.2/sp3 */
#include "m2c.h"
void fftsg_cftmdl1(s32, s32, s32);
void fftsg_cftrec1(s32, s32, s32, s32);
void fftsg_cftrec2(s32, s32, s32, s32);
void fftsg_cftexp1(s32, s32, s32, s32);

/* Processes an FFT sub-block of the first type: one stage, then four quarters by recursion if the size exceeds
 * 512. Probable name, from an older Ooura library version. */
void fftsg_cftrec1(s32 size, s32 data, s32 tableSize, s32 twiddles) {
    s32 quarter;

    quarter = size >> 2;
    fftsg_cftmdl1(size, data, twiddles + ((tableSize - (quarter * 2)) * 4));
    if (size > 0x200) {
        fftsg_cftrec1(quarter, data, tableSize, twiddles);
        fftsg_cftrec2(quarter, data + (quarter * 4), tableSize, twiddles);
        fftsg_cftrec1(quarter, data + ((quarter * 2) << 2), tableSize, twiddles);
        fftsg_cftrec1(quarter, data + ((quarter * 3) << 2), tableSize, twiddles);
    } else {
        fftsg_cftexp1(size, data, tableSize, twiddles);
    }
}
