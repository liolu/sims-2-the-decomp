/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139414 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk02139414;

extern u32 data_027e0004;
extern Unk02139414 gCardAccess;
s32 OS_GetLockID(void);
void CARD_LockBackup(u16);
void Card_OnAccessDone(void);
void CARD_ReadBackup(s32, s32, s32, void (*)(void), s32, s32);

/* Asynchronously reads size bytes of the save at address address into dest, then calls callback(userArg). */
void Card_ReadAsync(s32 address, s32 size, s32 dest, s32 callback, s32 userArg) {
    s32 lockId;
    data_027e0004 |= 0x400;
    lockId           = OS_GetLockID();
    gCardAccess.unk4 = callback;
    gCardAccess.unk8 = userArg;
    gCardAccess.unk0 = lockId;
    CARD_LockBackup(lockId);
    CARD_ReadBackup(address, dest, size, Card_OnAccessDone, 0, 1);
}
