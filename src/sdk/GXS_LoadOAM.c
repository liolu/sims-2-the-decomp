/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"
#include "nds_regs.h"

void MI_DmaCopy32(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void MIi_CpuCopy32(M2C_UNK, M2C_UNK, M2C_UNK);

extern s32 data_02138d28;

/* Library function: copies the sprite attributes of the sub screen to OAM. */
void GXS_LoadOAM(s32 srcData, s32 offset, s32 size) {
    if ((data_02138d28 != -1) && ((u32) size > 0x30U)) {
        MI_DmaCopy32(data_02138d28, srcData, offset + HW_OAM_SUB, size);
        return;
    }
    MIi_CpuCopy32(srcData, offset + HW_OAM_SUB, size);
}
