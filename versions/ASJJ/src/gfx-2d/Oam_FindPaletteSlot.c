/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gOamPaletteSlots;
extern s32 gScreen;

/* Searches the 16 sprite palette slots for one that already holds the palette, otherwise a free one; 0xFF = none. */
u32 Oam_FindPaletteSlot(u16 *paletteIds) {
    u32 slot;
    s32 var_r5;
    u32 found;
    s32 entry;

    entry = (gScreen * 0xC4) + (s32) &gOamPaletteSlots;
    found = 0xFF;
    slot  = 0;
loop_1:
    if (!(M2C_FIELD(entry, u8 *, 9) & 2)) {
        if (M2C_FIELD(entry, u16 *, 4) == 0xFF) {
            if (found == 0xFF) {
                found = slot;
            }
            goto block_10;
        }
        var_r5 = 0;
        if (*paletteIds == *M2C_FIELD(entry, u16 **, 0xC)) {
            var_r5 += 1;
        }
        if (var_r5 == 1) {
            found = slot;
        } else {
            goto block_10;
        }
    } else {
    block_10:
        slot += 1;
        entry += 0xC;
        if (slot <= 0xFU) {
            goto loop_1;
        }
    }
    return found;
}
