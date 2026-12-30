#include "m2c.h"

M2C_UNK FSi_ReadFileCore(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function (cartridge files): reads from a file, synchronously. */
void FS_ReadFile(M2C_UNK file, M2C_UNK dest, M2C_UNK length) {
    FSi_ReadFileCore(file, dest, length, 0);
}
