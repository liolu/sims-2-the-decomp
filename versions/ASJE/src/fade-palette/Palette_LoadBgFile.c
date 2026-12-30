/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 RomBin_Get();
M2C_UNK Mem_DmaCopy(M2C_UNK, s32, s32, s32, s32);
M2C_UNK MIi_CpuCopy16(s32, s32, s32);
extern u8 gPalette;
extern s32 gScreen;

/* Loads colorCount colors of rom.bin file fileId into the background palette at color color. */
void Palette_LoadBgFile(s32 fileId, s32 color, s32 colorCount) {
    s32 fileData;
    s32 *screenPalette;
    s32 shadow;
    s32 temp_r4;

    temp_r4       = colorCount;
    fileData      = RomBin_Get();
    temp_r4       = temp_r4 * 2;
    screenPalette = (s32 *) (&gPalette + (gScreen * 16));
    shadow        = screenPalette[0] + (color * 2);
    MIi_CpuCopy16(fileData, shadow, temp_r4);
    Mem_DmaCopy(3, shadow, screenPalette[1] + (color * 2), temp_r4, 0x10);
}
