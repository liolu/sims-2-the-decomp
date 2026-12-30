/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Random_GetUpTo(u16);
extern u8 data_ov013_0214ac78;

/* Places symbol symbol 3 times in random free boxes; if fillRest is nonzero, fills the remaining boxes with other
 * symbols. */
void CScratchPlayMenu_PlaceSymbol(s32 self, s32 symbol, s32 fillRest) {
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r7;
    u16 boxIndex;
    u16 temp_r5;
    u16 placed;

    placed = 0;
    do {
        temp_r1 = ((u16) (Random_GetUpTo(0xFFFDU) & 7) * 0xC) + self;
        if (M2C_FIELD(temp_r1, s32 *, 0x24) == -1) {
            placed += 1;
            M2C_FIELD(temp_r1, s32 *, 0x24) = symbol;
        }
    } while ((u32) placed < 3U);
    if (fillRest == 0) {
        return;
    }
    boxIndex = 0;
    temp_r5  = data_ov013_0214ac78 - 1;
    do {
        temp_r7 = (boxIndex * 0xC) + self;
        if (M2C_FIELD(temp_r7, s32 *, 0x24) == -1) {
            do {
            loop_8:
                temp_r0 = Random_GetUpTo(temp_r5);
                if (temp_r0 == M2C_FIELD(self, s32 *, 0xC8)) {
                    goto loop_8;
                }
            } while (temp_r0 == M2C_FIELD(self, s32 *, 0xCC));
            M2C_FIELD(temp_r7, s32 *, 0x24) = temp_r0;
        }
        boxIndex += 1;
    } while ((u32) boxIndex < 8U);
}
