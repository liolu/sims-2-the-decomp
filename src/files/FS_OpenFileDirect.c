/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ff9c8Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0x1C];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Func020ff9c8Obj;

s32 FSi_SendCommand(void *, M2C_UNK);

/* Library function (cartridge files): opens a file of an archive directly from its start and end offsets. */
s32 FS_OpenFileDirect(void *file, s32 archive, s32 imageTop, s32 imageBottom, s32 fileIndex) {
    Func020ff9c8Obj *obj = file;
    obj->unk_08          = archive;
    obj->unk_34          = fileIndex;
    obj->unk_2C          = imageTop;
    obj->unk_30          = imageBottom;
    if (FSi_SendCommand(obj, 7) == 0) {
        return 0;
    }
    obj->unk_0C = obj->unk_0C | 0x10;
    obj->unk_0C = obj->unk_0C & ~0x20;
    return 1;
}
