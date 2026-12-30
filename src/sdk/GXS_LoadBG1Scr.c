/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 G2S_GetBG1ScrPtr();
M2C_UNK MI_DmaCopy16(s32, M2C_UNK, s32, u32);
M2C_UNK MIi_CpuCopy16(M2C_UNK, s32, u32);
extern s32 data_02138d28;

/* Copies the tile map of background 1 of the sub screen to VRAM: srcData source, offset offset, size size, by DMA
 * if a channel is chosen. */
void GXS_LoadBG1Scr(M2C_UNK srcData, s32 offset, u32 size) {
    s32 bG1ScrPtr;

    bG1ScrPtr = G2S_GetBG1ScrPtr();
    if ((data_02138d28 != -1) && (size > 0x1CU)) {
        MI_DmaCopy16(data_02138d28, srcData, bG1ScrPtr + offset, size);
        return;
    }
    MIi_CpuCopy16(srcData, bG1ScrPtr + offset, size);
}
