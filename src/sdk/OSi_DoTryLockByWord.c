/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f9d68LockWord {
    u32 unk_00;
    s16 unk_04;
} Func020f9d68LockWord;

s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
s32 OS_DisableInterrupts_IrqAndFiq();
M2C_UNK OS_RestoreInterrupts_IrqAndFiq(s32);
s32 MI_SwapWord(s16, Func020f9d68LockWord *);

/* Library function: tries once to take a lock word. */
s32 OSi_DoTryLockByWord(s16 lockId, Func020f9d68LockWord *lockWord, M2C_UNK (*arg2)(), s32 disableFiq) {
    s32 temp_r0;
    s32 var_r5;

    if (disableFiq != 0) {
        var_r5 = OS_DisableInterrupts_IrqAndFiq();
    } else {
        var_r5 = OS_DisableInterrupts();
    }
    temp_r0 = MI_SwapWord(lockId, lockWord);
    if (temp_r0 == 0) {
        if (arg2 != NULL) {
            arg2();
        }
        lockWord->unk_04 = lockId;
    }
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(var_r5);
    } else {
        OS_RestoreInterrupts(var_r5);
    }
    return temp_r0;
}
