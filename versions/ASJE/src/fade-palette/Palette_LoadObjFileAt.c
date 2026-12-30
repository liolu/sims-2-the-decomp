/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Buffers0203f0c8 {
    u16 *src;
    u16 *dst;
} Buffers0203f0c8;

typedef struct Unk02139810 {
    Buffers0203f0c8 buffers0;
    Buffers0203f0c8 buffers1;
} Unk02139810;

extern Unk02139810 gPalette[];
extern s32 gScreen;
s32 RomBin_Get(s32);
void MIi_CpuCopy16(s32, void *, s32);
void Mem_DmaCopy(s32, void *, void *, s32, s32);

/* Loads colorCount colors of rom.bin file fileId, byte offset byteOffset, into the sprite palette at color
 * firstColor. */
void Palette_LoadObjFileAt(s32 fileId, s32 byteOffset, s32 firstColor, s32 colorCount) {
    s32 data                 = RomBin_Get(fileId);
    Buffers0203f0c8 *buffers = &gPalette[gScreen].buffers1;
    u16 *src                 = buffers->src + firstColor;
    MIi_CpuCopy16(data + byteOffset, src, colorCount * 2);
    Mem_DmaCopy(3, src, buffers->dst + firstColor, colorCount * 2, 0x10);
}
