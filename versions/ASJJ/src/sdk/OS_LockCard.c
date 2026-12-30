#include "m2c.h"

M2C_UNK OS_LockByWord(M2C_UNK, s32, M2C_UNK *);
extern M2C_UNK OSi_AllocateCardBus;

/* Library function: locks the game card bus. */
void OS_LockCard(M2C_UNK lockId) {
    OS_LockByWord(lockId, 0x027FFFE0, &OSi_AllocateCardBus);
}
