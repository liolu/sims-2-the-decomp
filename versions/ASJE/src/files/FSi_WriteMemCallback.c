/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK MI_CpuCopy8(M2C_UNK, s32, M2C_UNK);

/* Library function (cartridge files): archive write callback that copies to memory. */
s32 FSi_WriteMemCallback(void *archive, M2C_UNK source, s32 offset, M2C_UNK length) {
    MI_CpuCopy8(source, M2C_FIELD(archive, s32 *, 0x1C) + offset, length);
    return 0;
}
