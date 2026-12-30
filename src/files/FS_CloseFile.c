/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff8b4Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020ff8b4Obj;

s32 FSi_SendCommand(void *, M2C_UNK);

/* Library function (cartridge files): closes a file and marks it as no longer open. */
s32 FS_CloseFile(Func020ff8b4Obj *file) {
    if (FSi_SendCommand(file, 8) == 0) {
        return 0;
    }
    file->unk_08 = 0;
    file->unk_10 = 0xE;
    file->unk_0C = file->unk_0C & ~0x30;
    return 1;
}
