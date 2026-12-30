/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Processes the last four sub-blocks of an FFT, alternating the two variants, with 16 points (size = 0x80) or 8
 * points. 8.24 fixed point Ooura library. */
void fftsg_cftfx42(s32 size, s32 data, s32 tableSize, s32 twiddles) {
    s32 firstTable;
    s32 nextTable;
    if (size == 0x80) {
        firstTable = twiddles + ((tableSize - 8) * 4);
        fftsg_cftf161(data, firstTable);
        nextTable = twiddles + ((tableSize - 0x20) * 4);
        fftsg_cftf162(data + 0x80, nextTable);
        fftsg_cftf161(data + 0x100, firstTable);
        fftsg_cftf162(data + 0x180, nextTable);
        return;
    }
    nextTable = twiddles + ((tableSize - 0x10) * 4);
    fftsg_cftf081(data, nextTable);
    fftsg_cftf082(data + 0x40, nextTable);
    fftsg_cftf081(data + 0x80, nextTable);
    fftsg_cftf082(data + 0xC0, nextTable);
}
