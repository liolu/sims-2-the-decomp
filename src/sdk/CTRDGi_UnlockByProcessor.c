/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func021070A4Obj {
    s32 unk_00;
    s32 unk_04;
} Func021070A4Obj;

M2C_UNK OS_UnLockCartridge_Alias();
M2C_UNK OS_RestoreInterrupts(s32);

/* Library function: unlocks the cartridge bus held by this processor. */
void CTRDGi_UnlockByProcessor(s32 arg0, void *arg1) {
    Func021070A4Obj *obj = arg1;

    if (obj->unk_00 == 0) {
        OS_UnLockCartridge_Alias(arg0);
    }
    OS_RestoreInterrupts(obj->unk_04);
}
