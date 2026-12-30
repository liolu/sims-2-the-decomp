/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Sound_StartOutput();
M2C_UNK Sound_StopOutput();
s32 OS_GetLockID();
M2C_UNK OS_ReleaseLockID(u16);
M2C_UNK CARD_UnlockBackup(u16);
M2C_UNK CARD_LockBackup(u16);
M2C_UNK CARD_IdentifyBackup(s32);
s32 CARD_ReadBackup(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK CARD_Init();
extern s32 gCardAccess;
extern s32 data_027e0004;

/* Initializes the card, declares a save memory of type 0x1202 (2 Mbit flash) and returns 1 if a test read
 * succeeds. */
s32 Card_InitBackup(void) {
    M2C_UNK probe;
    s32 lockID;
    s32 result;

    CARD_Init();
    Sound_StopOutput();
    data_027e0004 |= 0x400;
    lockID      = OS_GetLockID();
    gCardAccess = lockID;
    if (lockID != -3) {
        CARD_LockBackup((u16) lockID);
    }
    CARD_IdentifyBackup(0x1202);
    result = CARD_ReadBackup(0, &probe, 1, 0, 0, 0);
    CARD_UnlockBackup((u16) gCardAccess);
    OS_ReleaseLockID((u16) gCardAccess);
    Sound_StartOutput();
    data_027e0004 &= ~0x400;
    if (result == 1) {
        return 1;
    }
    return 0;
}
