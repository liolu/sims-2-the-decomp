/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 MI_SwapWord(s16, void *);
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
s32 OS_DisableInterrupts_IrqAndFiq();
M2C_UNK OS_RestoreInterrupts_IrqAndFiq(s32);

/* Library function: tries once to take a lock word. */
s32 OSi_DoTryLockByWord(s16 lockId, void *lockWord, M2C_UNK (*arg2)(), s32 disableFiq) {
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
        M2C_FIELD(lockWord, s16 *, 4) = lockId;
    }
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(var_r5);
    } else {
        OS_RestoreInterrupts(var_r5);
    }
    return temp_r0;
}
