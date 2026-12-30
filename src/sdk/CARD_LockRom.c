/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_LockCard(M2C_UNK);
M2C_UNK CARDi_LockResource(M2C_UNK, M2C_UNK);

/* Library function: locks the card ROM with the lock id lockId. */
void CARD_LockRom(M2C_UNK lockId) {
    CARDi_LockResource(lockId, 1);
    OS_LockCard(lockId);
}
