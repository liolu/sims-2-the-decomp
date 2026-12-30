/* compiler: 1.2/sp3 */
#include "m2c.h"

void fftsg_cftx020(s32);
void fftsg_cftf040(s32);
void fftsg_cftf081(s32, s32);
void fftsg_cftf161(s32, s32);
void fftsg_cftfx41(s32, s32, s32, s32);
void fftsg_cftexp1(s32, s32, s32, s32);
void fftsg_cftrec2(s32, s32, s32, s32);
void fftsg_cftrec1(s32, s32, s32, s32);
void fftsg_cftf1st(s32, s32, s32);
void fftsg_bitrv208(s32);
void fftsg_bitrv216(s32);
void fftsg_bitrv2(s32, s32, s32);

/* Forward complex FFT: picks the stages according to the size size, then puts the data back in order. 8.24 fixed
 * point Ooura library. */
void fftsg_cftfsub(s32 size, s32 data, s32 indexTable, s32 tableSize, s32 twiddles) {
    s32 quarter;

    if (size > 0x20) {
        quarter = size >> 2;
        fftsg_cftf1st(size, data, twiddles + ((tableSize - quarter) * 4));
        if (size > 0x200) {
            fftsg_cftrec1(quarter, data, tableSize, twiddles);
            fftsg_cftrec2(quarter, data + (quarter * 4), tableSize, twiddles);
            fftsg_cftrec1(quarter, data + (quarter * 8), tableSize, twiddles);
            fftsg_cftrec1(quarter, data + ((quarter * 3) << 2), tableSize, twiddles);
        } else if (quarter > 0x20) {
            fftsg_cftexp1(size, data, tableSize, twiddles);
        } else {
            fftsg_cftfx41(size, data, tableSize, twiddles);
        }
        fftsg_bitrv2(size, indexTable, data);
        return;
    }
    if (size > 8) {
        if (size == 0x20) {
            fftsg_cftf161(data, twiddles + ((tableSize - 8) * 4));
            fftsg_bitrv216(data);
        } else {
            fftsg_cftf081(data, twiddles);
            fftsg_bitrv208(data);
        }
        return;
    }
    if (size == 8) {
        fftsg_cftf040(data);
        return;
    }
    if (size == 4) {
        fftsg_cftx020(data);
    }
}
