/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 data_0213d278;
extern u32 *data_0213d27c;
extern u32 *gRandomTable;
extern u32 data_0213d28c;

/* Initializes the Mersenne Twister table (624 words) with the seed seed. */
void Random_SetSeed(u32 seed) {
    u32 x = seed | 1, *s = gRandomTable;
    int j;
    data_0213d28c = seed;
    for (data_0213d278 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d278 = 0x26f;
    data_0213d27c = gRandomTable + 1;
}
