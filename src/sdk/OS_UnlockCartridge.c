#include "m2c.h"

M2C_UNK OSi_DoUnlockByWord(M2C_UNK, s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK OSi_FreeCartridgeBus;

/* Library function: unlocks the cartridge bus. */
void OS_UnlockCartridge(M2C_UNK lockId) {
    OSi_DoUnlockByWord(lockId, 0x027FFFE8, &OSi_FreeCartridgeBus, 1);
}
