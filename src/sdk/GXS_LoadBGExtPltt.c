/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK MI_DmaCopy32Async(s32, M2C_UNK, s32, s32, s32, s32);
M2C_UNK MIi_CpuCopy32(M2C_UNK, s32);
extern s32 data_02138d28;

/* Copies a background extended palette of the sub screen to VRAM (bank H, address 0x06898000), by DMA if a channel
 * is chosen. */
void GXS_LoadBGExtPltt(M2C_UNK srcData, s32 offset, s32 size) {
    if (data_02138d28 != -1) {
        MI_DmaCopy32Async(data_02138d28, srcData, offset + 0x6898000, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(srcData, offset + 0x6898000);
}
