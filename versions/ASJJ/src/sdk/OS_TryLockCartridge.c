#include "m2c.h"

M2C_UNK OSi_DoTryLockByWord(M2C_UNK, s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK OSi_AllocateCartridgeBus;

/* Library function: tries to lock the cartridge bus. */
void OS_TryLockCartridge(M2C_UNK lockId) {
    OSi_DoTryLockByWord(lockId, 0x027FFFE8, &OSi_AllocateCartridgeBus, 1);
}
