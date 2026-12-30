/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

M2C_UNK FSi_FindPath(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void FS_InitFile(void *);

/* Library function (cartridge files): finds the file identifier of a path; returns 1 on success. */
s32 FS_ConvertPathToFileID(s32 fileId, s32 path) {
    u8 finder[68];

    FS_InitFile(finder);
    if (FSi_FindPath((s32) finder, path, fileId, 0) != 0) {
        return 1;
    }
    return 0;
}
