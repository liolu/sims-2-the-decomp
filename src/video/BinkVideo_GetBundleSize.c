/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Computes the size in bytes of a decoder read buffer from the width (width), bits per value (valueBits) and
 * values per block (perBlock). */
s32 BinkVideo_GetBundleSize(s32 minCount, u32 width, u32 valueBits, s32 perBlock) {
    u32 roundedBits;

    roundedBits = valueBits;
    if (roundedBits <= 8U) {
        roundedBits = 8;
    } else if (roundedBits < 0x10U) {
        roundedBits = 0x10;
    }
    return (((u32) (minCount * roundedBits) >> 3) + ((u32) (roundedBits * ((width >> 3) * perBlock)) >> 3) + 3) & ~3;
}
