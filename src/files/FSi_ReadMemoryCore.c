/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MI_CpuCopy8(M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function (cartridge files): copies length bytes from source to dest and returns 0. */
s32 FSi_ReadMemoryCore(s32 arg0, M2C_UNK dest, M2C_UNK source, M2C_UNK length) {
    MI_CpuCopy8(source, dest, length);
    return 0;
}
