/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 CARD_GetResultCode(void);
extern void CARD_UnlockBackup(u16);
extern void OS_ReleaseLockID(u16);
extern s32 OS_GetLockID(void);
extern void CARD_LockBackup(u16);
extern s32 CARD_WriteAndVerifyBackup(s32, s32, s32, void *, s32, s32);
extern u8 gCardAccess;
extern s32 data_027e0004;
extern void Card_OnAccessDone(void);

/* Callback after the one byte test read: if it succeeded, starts the requested verified write, else calls the end
 * callback. */
void Card_OnWriteProbeDone(void) {
    s32 isOk;
    s32 lockId;
    s32 userArg;
    s32 userFn;
    s32 newLockId;

    if (CARD_GetResultCode() == 0) {
        isOk = 1;
    } else {
        isOk = 0;
    }
    lockId                       = *(s32 *) (&gCardAccess);
    *(u8 *) (&gCardAccess + 0xC) = isOk;
    CARD_UnlockBackup((u16) lockId);
    OS_ReleaseLockID((u16) * (s32 *) (&gCardAccess));
    data_027e0004 &= ~0x400;
    if (*(s32 *) (&gCardAccess + 4) != 0) {
        ((void (*)(s32)) * (s32 *) (&gCardAccess + 4))(*(s32 *) (&gCardAccess + 8));
    }
    if (*(u8 *) (&gCardAccess + 0xC) == 0) {
        if (*(s32 *) (&gCardAccess + 0x1C) == 0) {
            return;
        }
        ((void (*)(s32)) * (s32 *) (&gCardAccess + 0x1C))(*(s32 *) (&gCardAccess + 0x20));
        return;
    }
    userArg = *(s32 *) (&gCardAccess + 0x20);
    userFn  = *(s32 *) (&gCardAccess + 0x1C);
    data_027e0004 |= 0x400;
    newLockId                   = OS_GetLockID();
    *(s32 *) (&gCardAccess)     = newLockId;
    *(s32 *) (&gCardAccess + 4) = userFn;
    *(s32 *) (&gCardAccess + 8) = userArg;
    CARD_LockBackup((u16) newLockId);
    CARD_WriteAndVerifyBackup(*(s32 *) (&gCardAccess + 0x10), *(s32 *) (&gCardAccess + 0x18), *(s32 *) (&gCardAccess + 0x14),
                              (void *) Card_OnAccessDone, 0, 1);
}
