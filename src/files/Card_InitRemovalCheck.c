/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MIi_UnlockCard();
M2C_UNK MIi_LockCard();
s32 CARDi_ReadRomID();
M2C_UNK CARD_SetPulledOutCallback(M2C_UNK *);
extern s32 data_021397ec;
extern s32 data_027e0004;
extern M2C_UNK Card_OnRemoved;

/* Registers the card removal callback, remembers the card ID and enables the check (flag 0x40000000). */
void Card_InitRemovalCheck(void) {
    CARD_SetPulledOutCallback(&Card_OnRemoved);
    data_027e0004 |= 0x40000000;
    MIi_LockCard();
    data_021397ec = CARDi_ReadRomID();
    MIi_UnlockCard();
}
