/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0205F29CObj {
    u8 unk_00[0x8];
    u8 unk_08[0x21];
} Func0205F29CObj;

/* Returns the total number of dust piles over the 33 rooms; used for the maid's price (10 simoleons each). */
u16 Dust_CountAll(s32 dust) {
    Func0205F29CObj *obj = (Func0205F29CObj *) dust;
    u16 sum;
    u8 piles;
    u8 i;

    sum = 0;
    i   = 0;
    do {
        piles = obj->unk_08[i];
        i += 1;
        sum += piles;
    } while ((u32) i < 0x21U);
    return sum;
}
