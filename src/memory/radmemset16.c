/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Fills the memory dest with the 16-bit value value, repeated count times; RAD library function used by Bink. */
void radmemset16(s32 *dest, s32 value, u32 count) {
    s32 pattern;
    u32 wordCount;
    u32 i;
    wordCount = count >> 1;
    pattern   = value | (value << 0x10);
    i         = wordCount - 1;
    if (wordCount != 0) {
        do {
            *dest = pattern;
            dest++;
        } while (i-- != 0);
    }
    if (count & 1) {
        *(s16 *) dest = (s16) pattern;
    }
}
