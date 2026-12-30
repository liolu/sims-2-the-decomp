/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry0203e98c {
    u8 unk0[8];
    u8 unk8;
    u8 unk9[0xF];
} Entry0203e98c;

extern u8 data_021398b0[];
extern s32 gScreen;
s32 Palette_AddFade(s32, s32, s32, s32, s32, u16, s32);

/* Adds a fade that chains paletteCount palettes of 16 colors; same first arguments as Palette_AddFade. */
s32 Palette_AddFadeSequence(s32 firstColor, s32 colorCount, s32 steps, s32 delay, s32 fadeFlags, u16 fileId, s32 offset,
                            s32 paletteCount) {
    s32 index = Palette_AddFade(firstColor, colorCount, steps, delay, fadeFlags, fileId, offset);
    ((Entry0203e98c *) (data_021398b0 + gScreen * 0x120))[index].unk8 = paletteCount;
    return index;
}
