#include "m2c.h"

M2C_UNK CARD_UnlockRom(u16);
extern M2C_UNK data_02146364;

/* Library function: unlocks the game card access. */
void MIi_UnlockCard(void) {
    CARD_UnlockRom(M2C_FIELD(&data_02146364, u16 *, 4));
}
