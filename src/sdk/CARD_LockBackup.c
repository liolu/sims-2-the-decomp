#include "m2c.h"

M2C_UNK CARDi_LockResource(M2C_UNK, M2C_UNK);

/* Library function: locks the backup memory with the lock id lockId. */
void CARD_LockBackup(M2C_UNK lockId) {
    CARDi_LockResource(lockId, 2);
}
