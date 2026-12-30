/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
s32 OS_DisableInterrupts_IrqAndFiq();
M2C_UNK OS_RestoreInterrupts_IrqAndFiq(s32);

typedef struct Func020f9df8Obj {
    s32 unk_00;
    u16 unk_04;
} Func020f9df8Obj;

/* Library function: releases a lock word if the id is its owner. */
s32 OSi_DoUnlockByWord(s32 lockId, void *lockWord, M2C_UNK (*arg2)(), s32 disableFiq) {
    Func020f9df8Obj *obj = (Func020f9df8Obj *) lockWord;
    s32 var_r4;

    if (lockId != obj->unk_04) {
        return -2;
    }
    if (disableFiq != 0) {
        var_r4 = OS_DisableInterrupts_IrqAndFiq();
    } else {
        var_r4 = OS_DisableInterrupts();
    }
    obj->unk_04 = 0U;
    if (arg2 != NULL) {
        arg2();
    }
    obj->unk_00 = 0;
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(var_r4);
    } else {
        OS_RestoreInterrupts(var_r4);
    }
    return 0;
}
