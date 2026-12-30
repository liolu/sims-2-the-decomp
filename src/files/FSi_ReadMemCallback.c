/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020FF6CCObj {
    u8 unk_00[0x1C];
    s32 unk_1C;
} Func020FF6CCObj;

M2C_UNK MI_CpuCopy8(s32, M2C_UNK, M2C_UNK);

/* Library function (cartridge files): archive read callback that copies from memory. */
s32 FSi_ReadMemCallback(void *archive, M2C_UNK dest, s32 offset, M2C_UNK length) {
    Func020FF6CCObj *obj = archive;

    MI_CpuCopy8(obj->unk_1C + offset, dest, length);
    return 0;
}
