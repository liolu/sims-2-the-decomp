/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 G2S_GetBG2CharPtr();
M2C_UNK MI_DmaCopy32(s32, M2C_UNK, s32, u32);
M2C_UNK MIi_CpuCopy32(M2C_UNK, s32, u32);
extern s32 data_02138d28;

/* Copies the tiles of background 2 of the sub screen to VRAM: srcData source, offset offset, size size, by DMA if
 * a channel is chosen. */
void GXS_LoadBG2Char(M2C_UNK srcData, s32 offset, u32 size) {
    s32 bG2CharPtr;

    bG2CharPtr = G2S_GetBG2CharPtr();
    if ((data_02138d28 != -1) && (size > 0x30U)) {
        MI_DmaCopy32(data_02138d28, srcData, bG2CharPtr + offset, size);
        return;
    }
    MIi_CpuCopy32(srcData, bG2CharPtr + offset, size);
}
