/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" s32 RomBin_Get(void *);
extern "C" void MIi_CpuCopy16(s32, s32, s32);
extern "C" void Mem_DmaCopy(s32, s32, s32, s32, s32);
extern u8 gPalette;
extern s32 gScreen;

/* Loads colorCount colors of rom.bin file fileId, byte offset byteOffset, into the background palette at color
 * color. */
extern "C" void Palette_LoadBgFileAt(void *fileId, s32 byteOffset, s32 color, s32 colorCount) {
    s32 fileData;
    u8 *screenPalette;
    s32 shadow;
    s32 byteCount;
    fileData      = RomBin_Get(fileId);
    byteCount     = colorCount * 2;
    screenPalette = (u8 *) &gPalette + gScreen * 0x10;
    shadow        = *(s32 *) screenPalette + color * 2;
    MIi_CpuCopy16(fileData + byteOffset, shadow, byteCount);
    Mem_DmaCopy(3, shadow, *(s32 *) (screenPalette + 4) + color * 2, byteCount, 0x10);
}
