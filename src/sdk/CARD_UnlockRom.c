/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_UnlockCard();
M2C_UNK CARDi_UnlockResource(M2C_UNK, M2C_UNK);

/* Library function: unlocks the card ROM with the lock id lockId. */
void CARD_UnlockRom(M2C_UNK lockId) {
    OS_UnlockCard();
    CARDi_UnlockResource(lockId, 1);
}
