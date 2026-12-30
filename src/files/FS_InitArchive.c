/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);

typedef struct Func020FF0D0Obj {
    u8 unk_00[0xC];
    s16 unk_0C;
    s16 unk_0E;
} Func020FF0D0Obj;

/* Library function (cartridge files): zeroes an archive structure. */
void FS_InitArchive(void *archive) {
    Func020FF0D0Obj *obj = archive;

    MI_CpuFill8(archive, 0, 0x50);
    obj->unk_0C = 0;
    obj->unk_0E = 0;
}
