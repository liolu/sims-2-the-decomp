/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Text_LoadInkPalette(s32, M2C_UNK, s32);

/* Loads up to four ink0 inks ink0 to ink3 at colours 0, 3, 6 and 9; 0x2E = none, toSprites = use the sprite
 * toSprites. */
void Text_LoadInkPalettes(s32 ink0, s32 ink1, s32 ink2, s32 ink3, s32 toSprites) {
    if (ink0 != 0x2E) {
        Text_LoadInkPalette(ink0, 0, toSprites);
    }
    if (ink1 != 0x2E) {
        Text_LoadInkPalette(ink1, 3, toSprites);
    }
    if (ink2 != 0x2E) {
        Text_LoadInkPalette(ink2, 6, toSprites);
    }
    if (ink3 == 0x2E) {
        return;
    }
    Text_LoadInkPalette(ink3, 9, toSprites);
}
