/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MIi_InitCard();
M2C_UNK CARD_LockRom(u16);
extern M2C_UNK data_02146364;

/* Library function: locks the game card access. */
void MIi_LockCard(void) {
    MIi_InitCard();
    CARD_LockRom(M2C_FIELD(&data_02146364, u16 *, 4));
}
