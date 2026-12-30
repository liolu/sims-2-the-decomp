/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK FSi_WriteMemCallback;
extern M2C_UNK FSi_ReadMemCallback;

/* Library function (cartridge files): loads an archive: sets its base, tables and read/write callbacks and marks
 * it loaded. */
s32 FS_LoadArchive(void *archive, s32 base, s32 fatOffset, s32 fatLength, s32 fntOffset, s32 fntLength, M2C_UNK *readFunc,
                   M2C_UNK *writeFunc) {
    M2C_UNK *var_r1;
    M2C_UNK *var_r2;

    M2C_FIELD(archive, s32 *, 0x1C) = base;
    M2C_FIELD(archive, s32 *, 0x24) = fatLength;
    M2C_FIELD(archive, s32 *, 0x30) = fatOffset;
    M2C_FIELD(archive, s32 *, 0x20) = (s32) M2C_FIELD(archive, s32 *, 0x30);
    M2C_FIELD(archive, s32 *, 0x2C) = fntLength;
    var_r2                          = readFunc;
    M2C_FIELD(archive, s32 *, 0x34) = fntOffset;
    M2C_FIELD(archive, s32 *, 0x28) = (s32) M2C_FIELD(archive, s32 *, 0x34);
    if (var_r2 == NULL) {
        var_r2 = &FSi_ReadMemCallback;
    }
    var_r1                               = writeFunc;
    M2C_FIELD(archive, M2C_UNK **, 0x3C) = var_r2;
    if (var_r1 == NULL) {
        var_r1 = &FSi_WriteMemCallback;
    }
    M2C_FIELD(archive, M2C_UNK **, 0x40) = var_r1;
    M2C_FIELD(archive, M2C_UNK **, 0x44) = (M2C_UNK *) M2C_FIELD(archive, M2C_UNK **, 0x3C);
    M2C_FIELD(archive, s32 *, 0x38)      = 0;
    M2C_FIELD(archive, s32 *, 0x10)      = (s32) (M2C_FIELD(archive, s32 *, 0x10) | 2);
    return 1;
}
