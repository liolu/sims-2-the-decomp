#include "m2c.h"

M2C_UNK OSi_DoLockByWord(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: takes a lock word. */
void OS_LockByWord(M2C_UNK lockId, M2C_UNK lockWord, M2C_UNK ctrlFunc) {
    OSi_DoLockByWord(lockId, lockWord, ctrlFunc, 0);
}
