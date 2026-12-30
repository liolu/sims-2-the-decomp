/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"
extern "C" void fftsg_cftmdl2(s32, s32, s32);
extern "C" void fftsg_cftexp2(s32, s32, s32, s32);
extern "C" void fftsg_cftrec1(s32, s32, s32, s32);

/* Processes an FFT sub-block of the second type: one stage, then four quarters by recursion if the size exceeds
 * 512. Probable name, from an older Ooura library version. */
extern "C" void fftsg_cftrec2(s32 size, s32 data, s32 tableSize, s32 twiddles) {
    s32 quarter = size >> 2;
    fftsg_cftmdl2(size, data, twiddles + ((tableSize - size) * 4));
    if (size > 0x200) {
        fftsg_cftrec1(quarter, data, tableSize, twiddles);
        fftsg_cftrec2(quarter, data + (quarter * 4), tableSize, twiddles);
        fftsg_cftrec1(quarter, data + (quarter * 8), tableSize, twiddles);
        fftsg_cftrec2(quarter, data + ((quarter * 3) << 2), tableSize, twiddles);
        return;
    }
    fftsg_cftexp2(size, data, tableSize, twiddles);
}
