#include "m2c.h"

M2C_UNK FS_NotifyArchiveAsyncEnd(M2C_UNK, M2C_UNK);

/* Library function (cartridge files): end of an asynchronous ROM read, notifies the archive. */
void FSi_OnRomReadDone(M2C_UNK archive) {
    FS_NotifyArchiveAsyncEnd(archive, 0);
}
