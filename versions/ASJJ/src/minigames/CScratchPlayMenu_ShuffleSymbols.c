/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Random_GetUpTo(u16);
M2C_UNK CScratchPlayMenu_PlaceSymbol(s32, s32, M2C_UNK);
extern u8 data_ov013_0214a8d8;

/* Empties the 8 boxes, draws two different symbols (+0xC8 and +0xCC) and places each 3 times, so every ticket
 * holds two winning triples. */
void CScratchPlayMenu_ShuffleSymbols(s32 self) {
    s32 symbolA;
    s32 box;
    u16 boxIndex;
    u8 symbolCount;

    boxIndex = 0;
    do {
        box                         = (boxIndex * 0xC) + self;
        M2C_FIELD(box, s32 *, 0x24) = -1;
        M2C_FIELD(box, s16 *, 0x28) = 0;
        M2C_FIELD(box, s16 *, 0x2A) = 0;
        M2C_FIELD(box, s8 *, 0x2C)  = 0;
        M2C_FIELD(box, s8 *, 0x2D)  = 0;
        boxIndex += 1;
        M2C_FIELD(box, s8 *, 0x2E) = 0;
    } while ((u32) boxIndex < 8U);
    symbolCount                  = data_ov013_0214a8d8;
    M2C_FIELD(self, s32 *, 0xC8) = Random_GetUpTo((u16) (symbolCount - 1));
    do {
        M2C_FIELD(self, s32 *, 0xCC) = Random_GetUpTo((u16) (symbolCount - 1));
        symbolA                      = M2C_FIELD(self, s32 *, 0xC8);
    } while (symbolA == M2C_FIELD(self, s32 *, 0xCC));
    CScratchPlayMenu_PlaceSymbol(self, symbolA, 0);
    CScratchPlayMenu_PlaceSymbol(self, M2C_FIELD(self, s32 *, 0xCC), 1);
}
