/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139414 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Unk02139414;

extern u32 data_027e0004;
extern Unk02139414 gCardAccess;
s32 OS_GetLockID(void);
void CARD_LockBackup(u16);
void Card_OnWriteProbeDone(void);
void CARD_ReadBackup(s32, void *, s32, void (*)(void), s32, s32);

/* Asynchronously writes size bytes from source to save address address, then calls callback(userArg); tests the
 * card first. */
void Card_WriteAsync(s32 address, s32 size, s32 source, s32 callback, s32 userArg) {
    u8 probe[8];
    s32 lockId;
    gCardAccess.unk10 = address;
    gCardAccess.unk14 = size;
    gCardAccess.unk18 = source;
    gCardAccess.unk1C = callback;
    gCardAccess.unk20 = userArg;
    data_027e0004 |= 0x400;
    lockId           = OS_GetLockID();
    gCardAccess.unk0 = lockId;
    gCardAccess.unk4 = 0;
    gCardAccess.unk8 = 0;
    CARD_LockBackup(lockId);
    CARD_ReadBackup(address, probe, 1, Card_OnWriteProbeDone, 0, 1);
}
