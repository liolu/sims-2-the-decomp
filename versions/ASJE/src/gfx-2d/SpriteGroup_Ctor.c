/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, s32);
s32 Mem_NewArray(s32, M2C_UNK, M2C_UNK);

/* Builds an empty sprite group able to hold maxSprites sprites (capacity +4, count +6). */
void *SpriteGroup_Ctor(void *arg0, u16 maxSprites) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, u16 *, 4) = maxSprites;
    M2C_FIELD(arg0, s16 *, 6) = 0;
    M2C_FIELD(arg0, s32 *, 0) = Mem_NewArray(M2C_FIELD(arg0, u16 *, 4) * 4, 3, 4);
    Mem_Set(M2C_FIELD(arg0, s32 *, 0), 0, M2C_FIELD(arg0, u16 *, 4) * 4);
    return arg0;
}
