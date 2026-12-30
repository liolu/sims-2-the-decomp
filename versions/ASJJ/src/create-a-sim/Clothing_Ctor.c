/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);

/* Zeroes the wardrobe (game state +0xC): 6 choices, worn type 0, previous type 6 (none). */
void *Clothing_Ctor(void *arg0) {
    Mem_Set(arg0, 0, 6);
    M2C_FIELD(arg0, s8 *, 6) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 6;
    M2C_FIELD(arg0, s8 *, 8) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    return arg0;
}
