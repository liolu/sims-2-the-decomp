/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK fftsg_cftf082(s32, s32);
M2C_UNK fftsg_cftf081(s32, s32);
M2C_UNK fftsg_cftf162(s32, s32);
M2C_UNK fftsg_cftf161(s32, s32);

/* Processes the last four sub-blocks of an FFT with the first variant, except the second one, with 16 points (size
 * = 0x80) or 8 points. */
void fftsg_cftfx41(s32 size, s32 data, s32 tableSize, s32 twiddles) {
    s32 table16;
    s32 table8;

    if (size == 0x80) {
        table16 = twiddles + ((tableSize - 8) * 4);
        fftsg_cftf161(data, table16);
        fftsg_cftf162(data + 0x80, twiddles + ((tableSize - 0x20) * 4));
        fftsg_cftf161(data + 0x100, table16);
        fftsg_cftf161(data + 0x180, table16);
        return;
    }
    table8 = twiddles + ((tableSize - 0x10) * 4);
    fftsg_cftf081(data, table8);
    fftsg_cftf082(data + 0x40, table8);
    fftsg_cftf081(data + 0x80, table8);
    fftsg_cftf081(data + 0xC0, table8);
}
