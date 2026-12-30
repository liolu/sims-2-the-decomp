/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FSi_SendCommand(void *, M2C_UNK);

/* Library function (cartridge files): opens a file of an archive directly from its start and end offsets. */
s32 FS_OpenFileDirect(void *file, s32 archive, s32 imageTop, s32 imageBottom, s32 fileIndex) {
    M2C_FIELD(file, s32 *, 8)    = archive;
    M2C_FIELD(file, s32 *, 0x34) = fileIndex;
    M2C_FIELD(file, s32 *, 0x2C) = imageTop;
    M2C_FIELD(file, s32 *, 0x30) = imageBottom;
    if (FSi_SendCommand(file, 7) == 0) {
        return 0;
    }
    M2C_FIELD(file, s32 *, 0xC) = (s32) (M2C_FIELD(file, s32 *, 0xC) | 0x10);
    M2C_FIELD(file, s32 *, 0xC) = (s32) (M2C_FIELD(file, s32 *, 0xC) & ~0x20);
    return 1;
}
