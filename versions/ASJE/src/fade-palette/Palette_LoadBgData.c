/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gPalette;
extern s32 gScreen;
M2C_UNK Mem_DmaCopy(M2C_UNK, s32, s32, s32, s32);
M2C_UNK MIi_CpuCopy16(M2C_UNK, s32, s32);

/* Copies colorCount colors from source into the background palette starting at color color. */
void Palette_LoadBgData(M2C_UNK source, s32 color, s32 colorCount) {
    s32 screenPalette;
    s32 shadow;
    s32 byteCount;
    byteCount     = colorCount * 2;
    screenPalette = (s32) ((u8 *) &gPalette + (gScreen * 0x10));
    shadow        = *(s32 *) screenPalette + (color * 2);
    MIi_CpuCopy16(source, shadow, byteCount);
    Mem_DmaCopy(3, shadow, *(s32 *) (screenPalette + 4) + (color * 2), byteCount, 0x10);
}
