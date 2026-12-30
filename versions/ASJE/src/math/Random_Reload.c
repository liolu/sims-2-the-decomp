/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_0213d658;
extern u32 *data_0213d65c;
extern u32 *gRandomTable;
extern u32 data_0213d66c;

/* Regenerates the 624 words of the Mersenne Twister state table (gRandomTable) and returns the first tempered
 * value. */
u32 Random_Reload(void) {
    register u32 *p0 = gRandomTable, *p2 = gRandomTable + 2, *pM = gRandomTable + 397, s0, s1;
    register s32 j;

    if (data_0213d658 < -1) {
        register u32 x = (data_0213d66c | 1U) & 0xFFFFFFFFU, *s = gRandomTable;
        register s32 i;

        for (data_0213d658 = 0, *s++ = x, i = 624; --i; *s++ = (x *= 69069U) & 0xFFFFFFFFU)
            ;
    }

    data_0213d658 = 624 - 1, data_0213d65c = gRandomTable + 1;

    for (s0 = gRandomTable[0], s1 = gRandomTable[1], j = 624 - 397 + 1; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    }

    for (pM = gRandomTable, j = 397; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    }

    s1 = gRandomTable[0], *p0 = *pM ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    s1 ^= (s1 >> 11);
    s1 ^= (s1 << 7) & 0x9D2C5680U;
    s1 ^= (s1 << 15) & 0xEFC60000U;
    return (s1 ^ (s1 >> 18));
}
