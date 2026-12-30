#include "m2c.h"

M2C_UNK CARDi_UnlockResource(M2C_UNK, M2C_UNK);

/* Library function: unlocks the backup memory with the lock id lockId. */
void CARD_UnlockBackup(M2C_UNK lockId) {
    CARDi_UnlockResource(lockId, 2);
}
