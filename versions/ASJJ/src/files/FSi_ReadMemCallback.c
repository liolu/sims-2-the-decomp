/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK MI_CpuCopy8(s32, M2C_UNK, M2C_UNK);

/* Library function (cartridge files): archive read callback that copies from memory. */
s32 FSi_ReadMemCallback(void *archive, M2C_UNK dest, s32 offset, M2C_UNK length) {
    MI_CpuCopy8(M2C_FIELD(archive, s32 *, 0x1C) + offset, dest, length);
    return 0;
}
