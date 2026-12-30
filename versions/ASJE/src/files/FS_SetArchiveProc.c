#include "m2c.h"

/* Library function (cartridge files): sets the archive user command procedure and its command mask. */
void FS_SetArchiveProc(void *archive, s32 proc, s32 procFlags) {
    s32 var_r1;
    s32 var_r2;

    var_r1 = proc;
    var_r2 = procFlags;
    if (var_r2 == 0) {
        var_r1 = 0;
    } else if (var_r1 == 0) {
        var_r2 = 0;
    }
    M2C_FIELD(archive, s32 *, 0x48) = var_r1;
    M2C_FIELD(archive, s32 *, 0x4C) = var_r2;
}
