/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 RomBin_Get(s32);
M2C_UNK Mem_DmaCopy(M2C_UNK, s32, s32, s32, s32);
M2C_UNK MIi_CpuCopy16(s32, s32, s32);
extern M2C_UNK gPalette;
extern s32 gScreen;

/* Loads colorCount colors of rom.bin file fileId into the sprite palette at color color. */
void Palette_LoadObjFile(s32 fileId, s32 color, s32 colorCount) {
    s32 byteCount;
    s32 *q;
    s32 shadow;
    u8 *temp_r3;
    s32 fileData;

    fileData  = RomBin_Get(fileId);
    byteCount = colorCount * 2;
    temp_r3   = (u8 *) &gPalette + (gScreen * 0x10);
    q         = (s32 *) (temp_r3 + 8);
    shadow    = q[0] + (color * 2);
    MIi_CpuCopy16(fileData, shadow, byteCount);
    Mem_DmaCopy(3, shadow, q[1] + (color * 2), byteCount, 0x10);
}
