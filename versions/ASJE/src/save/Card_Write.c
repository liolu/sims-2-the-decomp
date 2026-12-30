/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0004;
extern s32 gCardAccess;

void Sound_StopOutput(void);
void Sound_StartOutput(void);
s32 OS_GetLockID(void);
void CARD_LockBackup(u16 v);
void CARD_UnlockBackup(u16 v);
void OS_ReleaseLockID(u16 v);
s32 CARD_WriteAndVerifyBackup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Blocking write of size bytes from source to save address address, with sound suspended; returns 0 on failure. */
u8 Card_Write(s32 address, s32 size, s32 source) {
    s32 result;
    s32 locked;
    s32 zero;
    s32 retries;
    s32 lockID;

    Sound_StopOutput();
    data_027e0004 |= 0x400;
    lockID      = OS_GetLockID();
    gCardAccess = lockID;
    if (lockID == -3) {
        locked = 0;
    } else {
        CARD_LockBackup((u16) lockID);
        locked = 1;
    }
    if (locked == 0) {
        return 0;
    }
    zero = retries = 0;
    do {
        result = CARD_WriteAndVerifyBackup(address, source, size, zero, zero, zero);
    } while (result == 0 && retries-- > 0);
    if (result == 0) {
        return 0;
    }
    CARD_UnlockBackup((u16) gCardAccess);
    OS_ReleaseLockID((u16) gCardAccess);
    Sound_StartOutput();
    data_027e0004 &= ~0x400;
    return (u8) result;
}
