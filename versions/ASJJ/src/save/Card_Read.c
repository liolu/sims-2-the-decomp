/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 data_027e0004;
extern s32 gCardAccess;
s32 Sound_StartOutput();
s32 Sound_StopOutput();
s32 OS_GetLockID();
void OS_ReleaseLockID(u16);
void CARD_UnlockBackup(u16);
void CARD_LockBackup(u16);
s32 CARD_ReadBackup(s32, s32, s32, s32, s32, s32);

/* Blocking read of size bytes of the save at address address into dest, with sound suspended; returns 0 on
 * failure. */
u8 Card_Read(s32 address, s32 size, s32 dest) {
    s32 retries;
    s32 zero;
    s32 result;
    s32 locked;

    Sound_StopOutput();
    data_027e0004 |= 0x400;
    gCardAccess = OS_GetLockID();
    if (gCardAccess == -3) {
        locked = 0;
    } else {
        CARD_LockBackup((u16) gCardAccess);
        locked = 1;
    }
    if (locked == 0) {
        return 0;
    }
    retries = 0;
    zero    = 0;
    do {
        result = CARD_ReadBackup(address, dest, size, zero, zero, zero);
        if (result != 0) {
            break;
        }
    } while (retries-- > 0);
    CARD_UnlockBackup((u16) gCardAccess);
    OS_ReleaseLockID((u16) gCardAccess);
    Sound_StartOutput();
    data_027e0004 &= ~0x400;
    if (result == 0) {
        return 0;
    }
    return (u8) result;
}
