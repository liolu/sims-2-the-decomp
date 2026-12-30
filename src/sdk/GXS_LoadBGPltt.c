/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"
#include "nds_regs.h"

void MI_DmaCopy16(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void MIi_CpuCopy16(M2C_UNK, M2C_UNK, M2C_UNK);

extern s32 data_02138d28;

/* Copies a background palette of the sub screen to 0x05000400: srcData source, offset offset, size size, by DMA if
 * a channel is chosen. */
void GXS_LoadBGPltt(s32 srcData, s32 offset, s32 size) {
    if ((data_02138d28 != -1) && ((u32) size > 0x1CU)) {
        MI_DmaCopy16(data_02138d28, srcData, offset + HW_BG_PLTT_SUB, size);
        return;
    }
    MIi_CpuCopy16(srcData, offset + HW_BG_PLTT_SUB, size);
}
