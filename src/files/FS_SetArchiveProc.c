#include "m2c.h"

typedef struct Func020FEE4CObj {
    u8 unk_00[0x48];
    s32 unk_48;
    s32 unk_4C;
} Func020FEE4CObj;

/* Library function (cartridge files): sets the archive user command procedure and its command mask. */
void FS_SetArchiveProc(void *archive, s32 proc, s32 procFlags) {
    Func020FEE4CObj *obj = archive;
    s32 var_r1;
    s32 var_r2;

    var_r1 = proc;
    var_r2 = procFlags;
    if (var_r2 == 0) {
        var_r1 = 0;
    } else if (var_r1 == 0) {
        var_r2 = 0;
    }
    obj->unk_48 = var_r1;
    obj->unk_4C = var_r2;
}
