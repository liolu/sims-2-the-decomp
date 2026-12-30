/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FSi_TranslateCommand(void *, s32);
M2C_UNK FSi_ReleaseCommand(void *, s32);
M2C_UNK FSi_ExecuteAsyncCommand();
s32 FSi_NextCommand(s32);

/* Library function (cartridge files): runs the command of a file, releases it and starts the next one; returns 1
 * on success. */
s32 FSi_ExecuteSyncCommand(void *file) {
    FSi_ReleaseCommand(file, FSi_TranslateCommand(file, M2C_FIELD(file, s32 *, 0x10)));
    if (FSi_NextCommand(M2C_FIELD(file, s32 *, 8)) != 0) {
        FSi_ExecuteAsyncCommand();
    }
    if (M2C_FIELD(file, s32 *, 0x14) == 0) {
        return 1;
    }
    return 0;
}
