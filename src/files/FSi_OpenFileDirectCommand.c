#include "m2c.h"

typedef struct Func020fe298Obj {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Func020fe298Obj;

/* Library function (cartridge files): command that opens a file from its start and end offsets. */
s32 FSi_OpenFileDirectCommand(Func020fe298Obj *file) {
    file->unk_20 = file->unk_2C;
    file->unk_28 = file->unk_2C;
    file->unk_24 = file->unk_30;
    file->unk_1C = file->unk_34;
    return 0;
}
