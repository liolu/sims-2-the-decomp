/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020FF6A0Obj {
    u8 unk_00[0x1C];
    s32 unk_1C;
} Func020FF6A0Obj;

M2C_UNK MI_CpuCopy8(M2C_UNK, s32, M2C_UNK);

/* Library function (cartridge files): archive write callback that copies to memory. */
s32 FSi_WriteMemCallback(void *archive, M2C_UNK source, s32 offset, M2C_UNK length) {
    Func020FF6A0Obj *obj = archive;

    MI_CpuCopy8(source, obj->unk_1C + offset, length);
    return 0;
}
