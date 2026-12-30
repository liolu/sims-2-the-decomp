/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK OS_ReleaseLockID(u16);
M2C_UNK CARD_UnlockBackup(u16);
s32 CARD_GetResultCode();
typedef struct {
    s32 a;
    void (*fn)(s32);
    s32 arg;
    s8 c;
} S;
extern S gCardAccess;
extern s32 data_027e0004;

/* Save access completion callback: records success, unlocks the card, then calls the registered user function. */
void Card_OnAccessDone(void) {
    gCardAccess.c = (CARD_GetResultCode() == 0);
    CARD_UnlockBackup((u16) gCardAccess.a);
    OS_ReleaseLockID((u16) gCardAccess.a);
    data_027e0004 &= ~0x400;
    if (gCardAccess.fn != NULL) {
        gCardAccess.fn(gCardAccess.arg);
    }
}
