/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void OSi_WaitByLoop(void);
M2C_UNK OSi_DoTryLockByWord(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: takes a lock word, retrying until it succeeds. */
void OSi_DoLockByWord(s32 lockId, s32 lockWord, s32 ctrlFunc, s32 disableFiq) {
    if (OSi_DoTryLockByWord(lockId, lockWord, ctrlFunc, disableFiq) <= 0) {
        return;
    }
    do {
        OSi_WaitByLoop();
    } while (OSi_DoTryLockByWord(lockId, lockWord, ctrlFunc, disableFiq) > 0);
}
