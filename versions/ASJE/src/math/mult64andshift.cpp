/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Multiplies a by b on 64 bits then shifts the result right by shift bits; Bink computation helper. */
extern "C" u32 mult64andshift(u32 a, u32 b, s32 shift) {
    u64 product;

    product = (u64) a * (u64) b;
    return (u32) (product >> shift);
}
