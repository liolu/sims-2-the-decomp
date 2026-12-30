#include "m2c.h"

M2C_UNK FS_LoadArchiveTables(M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK data_02147e34;

/* Library function (cartridge files): loads the file tables of the ROM archive into the given buffer. */
void FS_TryLoadTable(M2C_UNK buffer, M2C_UNK bufferSize) {
    FS_LoadArchiveTables(&data_02147e34, buffer, bufferSize);
}
