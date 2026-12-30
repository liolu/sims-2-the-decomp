/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Merges two symbol lists (srcA, srcB) of listLength elements into dst according to the bits of the mask mask.
 * Returns the number of bits used. */
s32 BinkVideo_MergeSymbols(u32 mask, u8 *dst, u8 *srcA, u8 *srcB, s32 listLength) {
    s32 ca       = listLength;
    s32 cb       = listLength;
    s32 usedBits = 0;
    do {
        u32 bit = mask & 1;
        usedBits++;
        if (bit) {
            *dst++ = *srcB++;
            cb--;
        } else {
            *dst++ = *srcA++;
            ca--;
        }
        mask >>= 1;
        if (ca == 0) {
            break;
        }
    } while (cb != 0);
    if (ca != 0) {
        do {
            *dst++ = *srcA++;
        } while (--ca != 0);
    } else if (cb != 0) {
        do {
            *dst++ = *srcB++;
        } while (--cb != 0);
    }
    return usedBits;
}
