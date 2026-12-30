/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 data_0213d658;
extern u32 *data_0213d65c;
extern u32 *gRandomTable;
extern u32 data_0213d66c;

/* Initializes the Mersenne Twister table (624 words) with the seed seed. */
void Random_SetSeed(u32 seed) {
    u32 x = seed | 1, *s = gRandomTable;
    int j;
    data_0213d66c = seed;
    for (data_0213d658 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d658 = 0x26f;
    data_0213d65c = gRandomTable + 1;
}
