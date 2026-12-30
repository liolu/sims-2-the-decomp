#include "m2c.h"

M2C_UNK OS_UnlockByWord(M2C_UNK, s32, M2C_UNK *);
extern M2C_UNK OSi_FreeCardBus;

/* Library function: unlocks the game card bus. */
void OS_UnlockCard(M2C_UNK lockId) {
    OS_UnlockByWord(lockId, 0x027FFFE0, &OSi_FreeCardBus);
}
