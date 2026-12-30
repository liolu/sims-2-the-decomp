/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_DmaCopy(M2C_UNK, s32, s32, s32, s32);
M2C_UNK MIi_CpuCopy16(M2C_UNK, s32, s32);

extern u8 gPalette;
extern s32 gScreen;

/* Copies colorCount colors from source into the sprite palette starting at color color. */
void Palette_LoadObjData(M2C_UNK source, s32 color, s32 colorCount) {
    u8 *e;
    s32 q;
    s32 byteCount;
    s32 shadow;
    s32 colorOffset;
    byteCount   = colorCount * 2;
    e           = &gPalette + gScreen * 0x10;
    colorOffset = color * 2;
    q           = (s32) e + 8;
    shadow      = *(s32 *) q + color * 2;
    MIi_CpuCopy16(source, shadow, byteCount);
    Mem_DmaCopy(3, shadow, *(s32 *) (q + 4) + colorOffset, byteCount, 0x10);
}
